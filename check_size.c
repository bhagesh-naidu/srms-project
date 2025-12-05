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
    printf("Struct size: %zu bytes\n", sizeof(struct student));
    printf("Offset of roll: %zu\n", offsetof(struct student, roll));
    printf("Offset of name: %zu\n", offsetof(struct student, name));
    printf("Offset of marks: %zu\n", offsetof(struct student, marks));
    printf("Offset of total: %zu\n", offsetof(struct student, total));
    printf("Offset of percentage: %zu\n", offsetof(struct student, percentage));
    printf("Offset of grade: %zu\n", offsetof(struct student, grade));
    return 0;
}
