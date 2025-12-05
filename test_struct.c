#include <stdio.h>
#include <string.h>

#define SUBJECT_COUNT 3

#pragma pack(push, 1)
struct student {
    int roll;
    char name[50];
    float marks[SUBJECT_COUNT];
    float total;
    float percentage;
    char grade;
};
#pragma pack(pop)

int main() {
    struct student s;
    FILE *fp = fopen("student.dat", "wb");
    int i;
    
    if (!fp) {
        printf("Error opening file\n");
        return 1;
    }
    
    // Test student data
    s.roll = 101;
    strcpy(s.name, "Rahul");
    s.marks[0] = 85.5f;
    s.marks[1] = 90.0f;
    s.marks[2] = 88.5f;
    s.total = 264.0f;
    s.percentage = 88.0f;
    s.grade = 'B';
    
    printf("Writing struct size: %zu bytes\n", sizeof(struct student));
    printf("Roll: %d\n", s.roll);
    printf("Name: %s\n", s.name);
    printf("Marks: %.1f, %.1f, %.1f\n", s.marks[0], s.marks[1], s.marks[2]);
    printf("Total: %.1f\n", s.total);
    printf("Percentage: %.1f\n", s.percentage);
    printf("Grade: %c\n", s.grade);
    
    fwrite(&s, sizeof(struct student), 1, fp);
    fclose(fp);
    
    // Now read it back
    fp = fopen("student.dat", "rb");
    struct student read_s;
    fread(&read_s, sizeof(struct student), 1, fp);
    
    printf("\nRead back:\n");
    printf("Roll: %d\n", read_s.roll);
    printf("Name: %s\n", read_s.name);
    printf("Marks: %.1f, %.1f, %.1f\n", read_s.marks[0], read_s.marks[1], read_s.marks[2]);
    printf("Total: %.1f\n", read_s.total);
    printf("Percentage: %.1f\n", read_s.percentage);
    printf("Grade: %c\n", read_s.grade);
    
    fclose(fp);
    return 0;
}
