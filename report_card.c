#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SUBJECTS 5
#define MAX_STUDENTS 100

struct Student {
    int roll;
    char name[50];
    float marks[SUBJECTS];
    float total;
    float average;
    char grade;
};

void calculateResults(struct Student *s) {
    s->total = 0;
    for (int i = 0; i < SUBJECTS; i++) {
        s->total += s->marks[i];
    }
    s->average = s->total / SUBJECTS;

    if (s->average >= 90) s->grade = 'A';
    else if (s->average >= 75) s->grade = 'B';
    else if (s->average >= 60) s->grade = 'C';
    else if (s->average >= 40) s->grade = 'D';
    else s->grade = 'F';
}

void inputStudent(struct Student *s) {
    printf("Enter Roll Number: ");
    scanf("%d", &s->roll);
    getchar(); // clear buffer

    printf("Enter Name: ");
    fgets(s->name, sizeof(s->name), stdin);
    s->name[strcspn(s->name, "\n")] = '\0'; // remove newline

    printf("Enter marks for %d subjects:\n", SUBJECTS);
    for (int i = 0; i < SUBJECTS; i++) {
        printf("Subject %d: ", i + 1);
        scanf("%f", &s->marks[i]);
    }

    calculateResults(s);
}

void displayStudent(struct Student s) {
    printf("\n--- Report Card ---\n");
    printf("Roll Number: %d\n", s.roll);
    printf("Name: %s\n", s.name);
    for (int i = 0; i < SUBJECTS; i++) {
        printf("Marks in Subject %d: %.2f\n", i + 1, s.marks[i]);
    }
    printf("Total Marks: %.2f\n", s.total);
    printf("Average: %.2f\n", s.average);
    printf("Grade: %c\n", s.grade);
    printf("-------------------\n");
}

int main() {
    struct Student students[MAX_STUDENTS];
    int count = 0;
    int choice;

    do {
        printf("\nStudent Report Card System\n");
        printf("1. Add Student\n");
        printf("2. Display All Report Cards\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                if (count < MAX_STUDENTS) {
                    inputStudent(&students[count]);
                    count++;
                } else {
                    printf("Student limit reached!\n");
                }
                break;

            case 2:
                for (int i = 0; i < count; i++) {
                    displayStudent(students[i]);
                }
                break;

            case 3:
                printf("Exiting program.\n");
                break;

            default:
                printf("Invalid choice. Try again.\n");
        }

    } while(choice != 3);

    return 0;
}
