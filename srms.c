/*
    Advanced Student Management System (More Enhanced)
    --------------------------------------------------
    Features:
    - Login system with roles: ADMIN / USER / STAFF / GUEST
    - Password masking (no plain-text password on screen)
    - 3 login attempts per login session
    - Role-based menus
    - Binary file storage for student records
    - Add / Display / Search / Update / Delete student
    - Report card with 3 subjects: Maths, Physics, Chemistry
    - Sorting (by Roll / by Percentage)
    - Class analytics (count, average, highest, lowest, pass %)
    - Basic UI with colors & pagination
    - Backup & Restore student data (Admin only)
    - Search by Name (partial, case-insensitive)
    - Filter by Grade (A/B/C/D/E/F)
    - Export to CSV for external viewing
    - Change password for current logged-in user
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define STUDENT_FILE "student.dat"
#define BACKUP_FILE  "student_backup.dat"
#define CREDENTIAL_FILE "credentials.txt"
#define CSV_FILE "students_report.csv"
#define SUBJECT_COUNT 3
#define MAX_STUDENTS 1000

/* --------- SUBJECT NAMES ---------- */
const char *subjectNames[SUBJECT_COUNT] = {
    "Maths",
    "Physics",
    "Chemistry"
};

/* --------- COLOR MACROS (ANSI) ---------- */
#define RESET   "\033[0m"
#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define CYAN    "\033[36m"
#define BOLD    "\033[1m"

/* ---------- PLATFORM SPECIFIC (getch) --------- */
#ifdef _WIN32
#include <conio.h>
#include <io.h>
#else
#include <termios.h>
#include <unistd.h>
int getch(void) {
    struct termios oldt, newt;
    int ch;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    return ch;
}
#endif

/* ---------- STUDENT STRUCTURE ---------- */
#pragma pack(push, 1)
struct student {
    int roll;
    char name[50];
    float marks[SUBJECT_COUNT];   // per-subject marks
    float total;
    float percentage;
    char grade;
#pragma pack(pop)
};

/* ---------- GLOBALS ---------- */
char currentRole[10];
char currentUser[50];

/* ---------- FUNCTION DECLARATIONS ---------- */
int  loginsystem();
void inputPassword(char *password, size_t maxLen);

void mainMenu();
void adminMenu();
void userMenu();
void staffMenu();
void guestMenu();

void addStudent();
void displayStudents();
void searchStudent();       // by roll
void searchStudentByName(); // new
void updateStudent();
void deleteStudent();

void viewReportCard();
void classAnalytics();
void sortStudentsMenu();

void backupData();
void restoreData();
void exportToCSV();         // new
void filterByGrade();       // new
void changePassword();      // new

/* helpers */
void clearScreen();
void clearInputBuffer();
void pressEnterToContinue();
void computeResult(struct student *s);
int  loadStudents(struct student *students, int maxCount);
void printStudentsArray(struct student *students, int count, int paginate);
void printStudentHeader();
void printStudentRow(const struct student *s);
void toLowerStr(char *s);

/*********************** MAIN *************************/
int main() {
    while (1) {
        if (loginsystem()) {
            mainMenu();
        } else {
            printf(RED "\nAccess Denied. Exiting...\n" RESET);
            break;
        }
    }
    return 0;
}

/**************** PASSWORD INPUT (MASKED) ***********************/
void inputPassword(char *password, size_t maxLen) {
    int i = 0;
    char ch;

    while (1) {
        ch = getch();

        if (ch == '\r' || ch == '\n') { // Enter
            password[i] = '\0';
            printf("\n");
            break;
        } else if (ch == 8 || ch == 127) { // Backspace
            if (i > 0) {
                i--;
                printf("\b \b");
            }
        } else if (i < (int)maxLen - 1) {
            password[i++] = ch;
            printf("*");
        }
    }
}

/**************** LOGIN SYSTEM (3 attempts) ***********************/
int loginsystem() {
    char username[50], password[50];
    char fileUser[50], filePass[50], fileRole[10];
    int attempts = 0;

    while (attempts < 3) {
        clearScreen();
        printf(CYAN BOLD "====== LOGIN ======\n" RESET);
        printf("Username: ");
        scanf("%49s", username);

        printf("Password: ");
        inputPassword(password, sizeof(password));

        FILE *fp = fopen(CREDENTIAL_FILE, "r");
        if (!fp) {
            printf(RED "Error: credentials.txt not found!\n" RESET);
            return 0;
        }

        int success = 0;
        while (fscanf(fp, "%49s %49s %9s", fileUser, filePass, fileRole) == 3) {
            if (strcmp(username, fileUser) == 0 &&
                strcmp(password, filePass) == 0) {

                strcpy(currentRole, fileRole);
                strcpy(currentUser, fileUser);
                fclose(fp);
                printf(GREEN "\nLogin Successful! Welcome, %s (%s)\n" RESET,
                       currentUser, currentRole);
                pressEnterToContinue();
                return 1;
            }
        }

        fclose(fp);
        attempts++;
        printf(RED "\nInvalid username or password. Attempts left: %d\n" RESET,
               3 - attempts);
        pressEnterToContinue();
    }

    return 0;
}

/**************** MAIN MENU **************************/
void mainMenu() {
    if (strcmp(currentRole, "ADMIN") == 0)
        adminMenu();
    else if (strcmp(currentRole, "USER") == 0)
        userMenu();
    else if (strcmp(currentRole, "STAFF") == 0)
        staffMenu();
    else
        guestMenu();
}

/**************** ADMIN MENU *************************/
void adminMenu() {
    int choice;

    do {
        clearScreen();
        printf(BOLD CYAN "===== ADMIN MENU ======\n" RESET);
        printf("Logged in as: " YELLOW "%s" RESET " (ADMIN)\n\n", currentUser);
        printf("1.  Add Student\n");
        printf("2.  Display Students\n");
        printf("3.  Search Student by Roll\n");
        printf("4.  Search Student by Name\n");
        printf("5.  Update Student\n");
        printf("6.  Delete Student\n");
        printf("7.  View Report Card (By Roll)\n");
        printf("8.  Class Analytics\n");
        printf("9.  Sort & Display Students\n");
        printf("10. Filter by Grade\n");
        printf("11. Backup Student Data\n");
        printf("12. Restore Student Data\n");
        printf("13. Export to CSV\n");
        printf("14. Change My Password\n");
        printf("15. Logout\n");
        printf("\nEnter Choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:  addStudent(); break;
            case 2:  displayStudents(); break;
            case 3:  searchStudent(); break;
            case 4:  searchStudentByName(); break;
            case 5:  updateStudent(); break;
            case 6:  deleteStudent(); break;
            case 7:  viewReportCard(); break;
            case 8:  classAnalytics(); break;
            case 9:  sortStudentsMenu(); break;
            case 10: filterByGrade(); break;
            case 11: backupData(); break;
            case 12: restoreData(); break;
            case 13: exportToCSV(); break;
            case 14: changePassword(); break;
            case 15:
                printf(YELLOW "Logging out...\n" RESET);
                pressEnterToContinue();
                return;
            default:
                printf(RED "Invalid Choice!\n" RESET);
                pressEnterToContinue();
        }
    } while (1);
}

/**************** USER MENU *************************/
void userMenu() {
    int choice;
    do {
        clearScreen();
        printf(BOLD CYAN "===== USER MENU ======\n" RESET);
        printf("Logged in as: " YELLOW "%s" RESET " (USER)\n\n", currentUser);
        printf("1. Display Students\n");
        printf("2. Search Student by Roll\n");
        printf("3. Search Student by Name\n");
        printf("4. View Report Card (By Roll)\n");
        printf("5. Filter by Grade\n");
        printf("6. Change My Password\n");
        printf("7. Logout\n");
        printf("\nEnter Choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: displayStudents(); break;
            case 2: searchStudent(); break;
            case 3: searchStudentByName(); break;
            case 4: viewReportCard(); break;
            case 5: filterByGrade(); break;
            case 6: changePassword(); break;
            case 7: return;
            default:
                printf(RED "Invalid Choice!\n" RESET);
                pressEnterToContinue();
        }
    } while (1);
}

/**************** STAFF MENU *************************/
void staffMenu() {
    int choice;
    do {
        clearScreen();
        printf(BOLD CYAN "===== STAFF MENU ======\n" RESET);
        printf("Logged in as: " YELLOW "%s" RESET " (STAFF)\n\n", currentUser);
        printf("1. Display Students\n");
        printf("2. Search Student by Roll\n");
        printf("3. Search Student by Name\n");
        printf("4. Update Student\n");
        printf("5. View Report Card (By Roll)\n");
        printf("6. Class Analytics\n");
        printf("7. Filter by Grade\n");
        printf("8. Change My Password\n");
        printf("9. Logout\n");
        printf("\nEnter Choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: displayStudents(); break;
            case 2: searchStudent(); break;
            case 3: searchStudentByName(); break;
            case 4: updateStudent(); break;
            case 5: viewReportCard(); break;
            case 6: classAnalytics(); break;
            case 7: filterByGrade(); break;
            case 8: changePassword(); break;
            case 9: return;
            default:
                printf(RED "Invalid Choice!\n" RESET);
                pressEnterToContinue();
        }
    } while (1);
}

/**************** GUEST MENU *************************/
void guestMenu() {
    clearScreen();
    printf(BOLD CYAN "===== GUEST MENU ======\n" RESET);
    printf(YELLOW "You can only view students.\n\n" RESET);
    displayStudents();
}

/**************** HELPER FUNCTIONS ******************/
void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
        /* discard */
    }
}

void pressEnterToContinue() {
    printf("\nPress Enter to continue...");
    clearInputBuffer();
    getchar();
}

/* compute total, percentage, grade */
void computeResult(struct student *s) {
    int i;
    s->total = 0.0f;
    for (i = 0; i < SUBJECT_COUNT; i++) {
        s->total += s->marks[i];
    }
    s->percentage = s->total / SUBJECT_COUNT;

    float p = s->percentage;
    if (p >= 90)       s->grade = 'A';
    else if (p >= 80)  s->grade = 'B';
    else if (p >= 70)  s->grade = 'C';
    else if (p >= 60)  s->grade = 'D';
    else if (p >= 50)  s->grade = 'E';
    else               s->grade = 'F';
}

/* Load students from file into array; return count */
int loadStudents(struct student *students, int maxCount) {
    FILE *fp = fopen(STUDENT_FILE, "rb");
    int count = 0;

    if (!fp) {
        return 0;
    }

    while (count < maxCount &&
           fread(&students[count], sizeof(struct student), 1, fp) == 1) {
        count++;
    }

    fclose(fp);
    return count;
}

/*************** PRINTING FUNCTIONS *****************/
void printStudentHeader() {
    int i;
    printf(BOLD "\n%-6s %-20s", "Roll", "Name");
    for (i = 0; i < SUBJECT_COUNT; i++) {
        printf(" %-10s", subjectNames[i]);
    }
    printf(" %-7s %-10s %-6s\n" RESET, "Total", "Percent", "Grade");
    printf("--------------------------------------------------------------------------\n");
}

void printStudentRow(const struct student *s) {
    int i;
    printf("%-6d %-20s", s->roll, s->name);
    for (i = 0; i < SUBJECT_COUNT; i++) {
        printf(" %-10.1f", s->marks[i]);
    }
    printf(" %-7.1f %-10.2f %-6c\n", s->total, s->percentage, s->grade);
}

void printStudentsArray(struct student *students, int count, int paginate) {
    int i;
    int pageSize = 5;
    int printed = 0;

    if (count == 0) {
        printf(RED "No student records found!\n" RESET);
        pressEnterToContinue();
        return;
    }

    printStudentHeader();
    for (i = 0; i < count; i++) {
        printStudentRow(&students[i]);
        printed++;

        if (paginate && printed % pageSize == 0 && i != count - 1) {
            pressEnterToContinue();
            clearScreen();
            printStudentHeader();
        }
    }

    printf("\nTotal students: %d\n", count);
    pressEnterToContinue();
}

/**************** STUDENT FUNCTIONS ******************/
void addStudent() {
    struct student s;
    FILE *fp = fopen(STUDENT_FILE, "ab");
    int i;

    if (!fp) {
        printf(RED "Error opening file for writing!\n" RESET);
        pressEnterToContinue();
        return;
    }

    clearScreen();
    printf(BOLD CYAN "=== Add New Student ===\n" RESET);
    printf("Enter Roll Number: ");
    scanf("%d", &s.roll);

    printf("Enter Name (no spaces): ");
    scanf("%49s", s.name);

    for (i = 0; i < SUBJECT_COUNT; i++) {
        do {
            printf("Enter Marks in %s (0-100): ", subjectNames[i]);
            scanf("%f", &s.marks[i]);
            if (s.marks[i] < 0 || s.marks[i] > 100) {
                printf(RED "Invalid marks! Please enter between 0 and 100.\n" RESET);
            }
        } while (s.marks[i] < 0 || s.marks[i] > 100);
    }

    computeResult(&s);

    fwrite(&s, sizeof(struct student), 1, fp);
    fclose(fp);

    printf(GREEN "\nStudent Added Successfully!\n" RESET);
    pressEnterToContinue();
}

void displayStudents() {
    struct student students[MAX_STUDENTS];
    int count;

    clearScreen();
    printf(BOLD CYAN "=== Student Records ===\n" RESET);

    count = loadStudents(students, MAX_STUDENTS);
    printStudentsArray(students, count, 1);
}

void searchStudent() {
    int roll, found = 0;
    struct student s;
    FILE *fp;

    clearScreen();
    printf(BOLD CYAN "=== Search Student by Roll ===\n" RESET);
    printf("Enter Roll Number to Search: ");
    scanf("%d", &roll);

    fp = fopen(STUDENT_FILE, "rb");
    if (!fp) {
        printf(RED "No student file found!\n" RESET);
        pressEnterToContinue();
        return;
    }

    while (fread(&s, sizeof(struct student), 1, fp) == 1) {
        if (s.roll == roll) {
            printf(GREEN "\nRecord Found:\n" RESET);
            printStudentHeader();
            printStudentRow(&s);
            found = 1;
            break;
        }
    }

    fclose(fp);
    if (!found)
        printf(RED "\nStudent with roll %d not found!\n" RESET, roll);

    pressEnterToContinue();
}

/* helper: lowercase string */
void toLowerStr(char *s) {
    for (; *s; s++) {
        *s = (char)tolower((unsigned char)*s);
    }
}

/**************** SEARCH BY NAME (NEW) ******************/
void searchStudentByName() {
    struct student students[MAX_STUDENTS];
    int count = loadStudents(students, MAX_STUDENTS);
    char name[50], tempName[50], tempStudentName[50];
    int i, found = 0;

    clearScreen();
    printf(BOLD CYAN "=== Search Student by Name ===\n" RESET);

    if (count == 0) {
        printf(RED "No student records to search.\n" RESET);
        pressEnterToContinue();
        return;
    }

    printf("Enter name or part of name (no spaces): ");
    scanf("%49s", name);

    strcpy(tempName, name);
    toLowerStr(tempName);

    printStudentHeader();
    for (i = 0; i < count; i++) {
        strcpy(tempStudentName, students[i].name);
        toLowerStr(tempStudentName);

        if (strstr(tempStudentName, tempName) != NULL) {
            printStudentRow(&students[i]);
            found = 1;
        }
    }

    if (!found) {
        printf(RED "\nNo students matched the given name.\n" RESET);
    }

    pressEnterToContinue();
}

void updateStudent() {
    int roll, found = 0, i;
    struct student s;
    FILE *fp, *temp;

    clearScreen();
    printf(BOLD CYAN "=== Update Student ===\n" RESET);
    printf("Enter Roll Number to Update: ");
    scanf("%d", &roll);

    fp = fopen(STUDENT_FILE, "rb");
    if (!fp) {
        printf(RED "No student file found!\n" RESET);
        pressEnterToContinue();
        return;
    }

    temp = fopen("temp.dat", "wb");
    if (!temp) {
        fclose(fp);
        printf(RED "Error opening temporary file!\n" RESET);
        pressEnterToContinue();
        return;
    }

    while (fread(&s, sizeof(struct student), 1, fp) == 1) {
        if (s.roll == roll) {
            found = 1;
            printf(YELLOW "\nCurrent Record:\n" RESET);
            printStudentHeader();
            printStudentRow(&s);

            printf("\nEnter New Name (no spaces): ");
            scanf("%49s", s.name);

            for (i = 0; i < SUBJECT_COUNT; i++) {
                do {
                    printf("Enter New Marks in %s (0-100): ", subjectNames[i]);
                    scanf("%f", &s.marks[i]);
                    if (s.marks[i] < 0 || s.marks[i] > 100) {
                        printf(RED "Invalid marks! Please enter between 0 and 100.\n" RESET);
                    }
                } while (s.marks[i] < 0 || s.marks[i] > 100);
            }

            computeResult(&s);
        }
        fwrite(&s, sizeof(struct student), 1, temp);
    }

    fclose(fp);
    fclose(temp);

    remove(STUDENT_FILE);
    rename("temp.dat", STUDENT_FILE);

    if (found)
        printf(GREEN "\nRecord Updated Successfully!\n" RESET);
    else
        printf(RED "\nStudent Not Found!\n" RESET);

    pressEnterToContinue();
}

void deleteStudent() {
    int roll, found = 0;
    struct student s;
    FILE *fp, *temp;

    clearScreen();
    printf(BOLD CYAN "=== Delete Student ===\n" RESET);
    printf("Enter Roll Number to Delete: ");
    scanf("%d", &roll);

    fp = fopen(STUDENT_FILE, "rb");
    if (!fp) {
        printf(RED "No student file found!\n" RESET);
        pressEnterToContinue();
        return;
    }

    temp = fopen("temp.dat", "wb");
    if (!temp) {
        fclose(fp);
        printf(RED "Error opening temporary file!\n" RESET);
        pressEnterToContinue();
        return;
    }

    while (fread(&s, sizeof(struct student), 1, fp) == 1) {
        if (s.roll == roll) {
            found = 1; // skip writing (delete)
        } else {
            fwrite(&s, sizeof(struct student), 1, temp);
        }
    }

    fclose(fp);
    fclose(temp);

    remove(STUDENT_FILE);
    rename("temp.dat", STUDENT_FILE);

    if (found)
        printf(GREEN "\nRecord Deleted Successfully!\n" RESET);
    else
        printf(RED "\nStudent Not Found!\n" RESET);

    pressEnterToContinue();
}

/**************** REPORT CARD ******************/
void viewReportCard() {
    int roll, found = 0, i;
    struct student s;
    FILE *fp;

    clearScreen();
    printf(BOLD CYAN "=== View Report Card ===\n" RESET);
    printf("Enter Roll Number: ");
    scanf("%d", &roll);

    fp = fopen(STUDENT_FILE, "rb");
    if (!fp) {
        printf(RED "No student file found!\n" RESET);
        pressEnterToContinue();
        return;
    }

    while (fread(&s, sizeof(struct student), 1, fp) == 1) {
        if (s.roll == roll) {
            found = 1;
            break;
        }
    }
    fclose(fp);

    if (!found) {
        printf(RED "\nStudent with roll %d not found!\n" RESET, roll);
        pressEnterToContinue();
        return;
    }

    printf(GREEN "\n===== REPORT CARD =====\n" RESET);
    printf("Roll No   : %d\n", s.roll);
    printf("Name      : %s\n", s.name);
    for (i = 0; i < SUBJECT_COUNT; i++) {
        printf("%-10s: %.2f\n", subjectNames[i], s.marks[i]);
    }
    printf("----------------------------\n");
    printf("Total     : %.2f\n", s.total);
    printf("Percentage: %.2f\n", s.percentage);
    printf("Grade     : %c\n", s.grade);
    printf("----------------------------\n");

    pressEnterToContinue();
}

/**************** CLASS ANALYTICS ******************/
void classAnalytics() {
    struct student students[MAX_STUDENTS];
    int count = loadStudents(students, MAX_STUDENTS);
    int i;
    float totalPercent = 0.0f;
    float highest = -1.0f, lowest = 101.0f;
    int passCount = 0;

    clearScreen();
    printf(BOLD CYAN "=== Class Analytics ===\n" RESET);

    if (count == 0) {
        printf(RED "No student records to analyze.\n" RESET);
        pressEnterToContinue();
        return;
    }

    for (i = 0; i < count; i++) {
        float p = students[i].percentage;
        totalPercent += p;
        if (p > highest) highest = p;
        if (p < lowest)  lowest = p;
        if (students[i].grade != 'F') passCount++;
    }

    printf("Total Students       : %d\n", count);
    printf("Average Percentage   : %.2f\n", totalPercent / count);
    printf("Highest Percentage   : %.2f\n", highest);
    printf("Lowest Percentage    : %.2f\n", lowest);
    printf("Pass Count           : %d\n", passCount);
    printf("Pass Percentage      : %.2f%%\n",
           (passCount * 100.0f) / count);

    pressEnterToContinue();
}

/**************** FILTER BY GRADE (NEW) ******************/
void filterByGrade() {
    struct student students[MAX_STUDENTS];
    int count = loadStudents(students, MAX_STUDENTS);
    char grade;
    int i, found = 0;

    clearScreen();
    printf(BOLD CYAN "=== Filter Students by Grade ===\n" RESET);

    if (count == 0) {
        printf(RED "No student records to filter.\n" RESET);
        pressEnterToContinue();
        return;
    }

    printf("Enter Grade to filter (A/B/C/D/E/F): ");
    scanf(" %c", &grade);
    grade = (char)toupper((unsigned char)grade);

    if (grade < 'A' || grade > 'F') {
        printf(RED "Invalid grade input.\n" RESET);
        pressEnterToContinue();
        return;
    }

    printStudentHeader();
    for (i = 0; i < count; i++) {
        if (students[i].grade == grade) {
            printStudentRow(&students[i]);
            found = 1;
        }
    }

    if (!found) {
        printf(RED "\nNo students found with grade %c.\n" RESET, grade);
    }

    pressEnterToContinue();
}

/**************** SORTING MENU ******************/
void sortStudentsMenu() {
    struct student students[MAX_STUDENTS];
    int count = loadStudents(students, MAX_STUDENTS);
    int choice, i, j;

    clearScreen();
    printf(BOLD CYAN "=== Sort & Display Students ===\n" RESET);

    if (count == 0) {
        printf(RED "No student records to sort.\n" RESET);
        pressEnterToContinue();
        return;
    }

    printf("1. Sort by Roll Number (Ascending)\n");
    printf("2. Sort by Percentage (Descending)\n");
    printf("Enter choice: ");
    scanf("%d", &choice);

    /* Simple bubble sort */
    if (choice == 1) {
        for (i = 0; i < count - 1; i++) {
            for (j = 0; j < count - i - 1; j++) {
                if (students[j].roll > students[j + 1].roll) {
                    struct student temp = students[j];
                    students[j] = students[j + 1];
                    students[j + 1] = temp;
                }
            }
        }
        printf(GREEN "\nSorted by Roll (Ascending).\n" RESET);
    } else if (choice == 2) {
        for (i = 0; i < count - 1; i++) {
            for (j = 0; j < count - i - 1; j++) {
                if (students[j].percentage < students[j + 1].percentage) {
                    struct student temp = students[j];
                    students[j] = students[j + 1];
                    students[j + 1] = temp;
                }
            }
        }
        printf(GREEN "\nSorted by Percentage (Descending).\n" RESET);
    } else {
        printf(RED "Invalid choice!\n" RESET);
        pressEnterToContinue();
        return;
    }

    printStudentsArray(students, count, 1);
}

/**************** BACKUP & RESTORE ******************/
void backupData() {
    FILE *src = fopen(STUDENT_FILE, "rb");
    FILE *dest;
    int ch;

    clearScreen();
    printf(BOLD CYAN "=== Backup Student Data ===\n" RESET);

    if (!src) {
        printf(RED "No student data to backup.\n" RESET);
        pressEnterToContinue();
        return;
    }

    dest = fopen(BACKUP_FILE, "wb");
    if (!dest) {
        fclose(src);
        printf(RED "Error creating backup file!\n" RESET);
        pressEnterToContinue();
        return;
    }

    while ((ch = fgetc(src)) != EOF) {
        fputc(ch, dest);
    }

    fclose(src);
    fclose(dest);

    printf(GREEN "Backup created successfully in file: %s\n" RESET, BACKUP_FILE);
    pressEnterToContinue();
}

void restoreData() {
    FILE *src = fopen(BACKUP_FILE, "rb");
    FILE *dest;
    int ch;

    clearScreen();
    printf(BOLD CYAN "=== Restore Student Data ===\n" RESET);

    if (!src) {
        printf(RED "No backup file found (%s).\n" RESET, BACKUP_FILE);
        pressEnterToContinue();
        return;
    }

    dest = fopen(STUDENT_FILE, "wb");
    if (!dest) {
        fclose(src);
        printf(RED "Error restoring to student file!\n" RESET);
        pressEnterToContinue();
        return;
    }

    while ((ch = fgetc(src)) != EOF) {
        fputc(ch, dest);
    }

    fclose(src);
    fclose(dest);

    printf(GREEN "Student data restored successfully from backup.\n" RESET);
    pressEnterToContinue();
}

/**************** EXPORT TO CSV (NEW) ******************/
void exportToCSV() {
    struct student students[MAX_STUDENTS];
    int count = loadStudents(students, MAX_STUDENTS);
    FILE *fp;
    int i, j;

    clearScreen();
    printf(BOLD CYAN "=== Export to CSV ===\n" RESET);

    if (count == 0) {
        printf(RED "No student records to export.\n" RESET);
        pressEnterToContinue();
        return;
    }

    fp = fopen(CSV_FILE, "w");
    if (!fp) {
        printf(RED "Error creating CSV file!\n" RESET);
        pressEnterToContinue();
        return;
    }

    /* Header row */
    fprintf(fp, "Roll,Name");
    for (i = 0; i < SUBJECT_COUNT; i++) {
        fprintf(fp, ",%s", subjectNames[i]);
    }
    fprintf(fp, ",Total,Percentage,Grade\n");

    /* Data rows */
    for (i = 0; i < count; i++) {
        fprintf(fp, "%d,%s", students[i].roll, students[i].name);
        for (j = 0; j < SUBJECT_COUNT; j++) {
            fprintf(fp, ",%.2f", students[i].marks[j]);
        }
        fprintf(fp, ",%.2f,%.2f,%c\n",
                students[i].total, students[i].percentage, students[i].grade);
    }

    fclose(fp);
    printf(GREEN "Exported successfully to %s\n" RESET, CSV_FILE);
    pressEnterToContinue();
}

/**************** CHANGE PASSWORD (NEW) ******************/
void changePassword() {
    char oldPass[50], newPass1[50], newPass2[50];
    char fileUser[50], filePass[50], fileRole[10];
    FILE *src, *temp;
    int found = 0;

    clearScreen();
    printf(BOLD CYAN "=== Change My Password ===\n" RESET);

    printf("Enter current password: ");
    inputPassword(oldPass, sizeof(oldPass));

    src = fopen(CREDENTIAL_FILE, "r");
    if (!src) {
        printf(RED "credentials.txt not found!\n" RESET);
        pressEnterToContinue();
        return;
    }

    temp = fopen("cred_temp.txt", "w");
    if (!temp) {
        fclose(src);
        printf(RED "Error opening temporary file for credentials!\n" RESET);
        pressEnterToContinue();
        return;
    }

    while (fscanf(src, "%49s %49s %9s", fileUser, filePass, fileRole) == 3) {
        if (strcmp(fileUser, currentUser) == 0) {
            /* Check old password */
            if (strcmp(filePass, oldPass) != 0) {
                printf(RED "\nCurrent password is incorrect. Password not changed.\n" RESET);
                /* write back unchanged */
                fprintf(temp, "%s %s %s\n", fileUser, filePass, fileRole);
            } else {
                found = 1;
                printf("Enter new password: ");
                inputPassword(newPass1, sizeof(newPass1));
                printf("Confirm new password: ");
                inputPassword(newPass2, sizeof(newPass2));

                if (strcmp(newPass1, newPass2) != 0 || strlen(newPass1) == 0) {
                    printf(RED "\nPasswords do not match or are empty. Password not changed.\n" RESET);
                    fprintf(temp, "%s %s %s\n", fileUser, filePass, fileRole);
                } else {
                    fprintf(temp, "%s %s %s\n", fileUser, newPass1, fileRole);
                    printf(GREEN "\nPassword changed successfully!\n" RESET);
                }
            }
        } else {
            fprintf(temp, "%s %s %s\n", fileUser, filePass, fileRole);
        }
    }

    fclose(src);
    fclose(temp);

    remove(CREDENTIAL_FILE);
    rename("cred_temp.txt", CREDENTIAL_FILE);

    if (!found) {
        printf(RED "\nUser entry not found in credentials file.\n" RESET);
    }

    pressEnterToContinue();
}
