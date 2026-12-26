
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define FILE_NAME "../data/students.txt"
#define TEMP_FILE "../data/temp.txt"
#define BACKUP_FILE "../data/students_backup.txt"

struct Student {
    int rollNumber;
    char name[50];
    float marks;
};

// Safely read a line
int readStudentLine(const char *message, char *buffer, size_t size) {
    int ch;

    printf("%s", message);

    if (fgets(buffer, (int)size, stdin) == NULL) {
        return 0;
    }

    if (strchr(buffer, '\n') == NULL && !feof(stdin)) {
        while ((ch = getchar()) != '\n' && ch != EOF) {
        }
        return 0;
    }

    buffer[strcspn(buffer, "\n")] = '\0';
    return 1;
}

// Read an integer without conflicting with main.c
int readStudentInteger(const char *message, int *value) {
    char input[100];
    char extra;

    if (!readStudentLine(message, input, sizeof(input))) {
        return 0;
    }

    return sscanf(input, " %d %c", value, &extra) == 1;
}

// Validate student name
int validStudentName(const char *name) {
    int i;

    if (name[0] == '\0') {
        return 0;
    }

    for (i = 0; name[i] != '\0'; i++) {
        if (name[i] == '|') {
            return 0;
        }
    }

    return 1;
}

// Check duplicate roll number
int rollExists(int roll) {
    struct Student s;
    FILE *fp = fopen(FILE_NAME, "r");

    if (fp == NULL) {
        return 0;
    }

    while (fscanf(fp, "%d|%49[^|]|%f",
                  &s.rollNumber, s.name, &s.marks) == 3) {
        if (s.rollNumber == roll) {
            fclose(fp);
            return 1;
        }
    }

    fclose(fp);
    return 0;
}

// Add student
void addStudent(void) {
    struct Student s;
    FILE *fp;
    char input[100];
    char extra;

    if (!readStudentInteger("\nEnter Roll Number: ", &s.rollNumber) ||
        s.rollNumber <= 0) {
        printf("Invalid roll number!\n");
        return;
    }

    if (rollExists(s.rollNumber)) {
        printf("Roll number already exists!\n");
        return;
    }

    if (!readStudentLine("Enter Student Name: ", s.name, sizeof(s.name)) ||
        !validStudentName(s.name)) {
        printf("Invalid name! Do not use the | character.\n");
        return;
    }

    if (!readStudentLine("Enter Marks (0-100): ", input, sizeof(input)) ||
        sscanf(input, " %f %c", &s.marks, &extra) != 1 ||
        s.marks < 0 || s.marks > 100) {
        printf("Invalid marks!\n");
        return;
    }

    fp = fopen(FILE_NAME, "a");

    if (fp == NULL) {
        printf("Unable to open student file!\n");
        return;
    }

    fprintf(fp, "%d|%s|%.2f\n",
            s.rollNumber, s.name, s.marks);

    fclose(fp);
    printf("\nStudent added successfully!\n");
}

// View all students
void viewStudents(void) {
    struct Student s;
    FILE *fp = fopen(FILE_NAME, "r");

    if (fp == NULL) {
        printf("\nNo student records found.\n");
        return;
    }

    printf("\n========== STUDENT RECORDS ==========\n");
    printf("%-12s %-25s %-10s\n",
           "Roll Number", "Name", "Marks");

    while (fscanf(fp, "%d|%49[^|]|%f",
                  &s.rollNumber, s.name, &s.marks) == 3) {
        printf("%-12d %-25s %-10.2f\n",
               s.rollNumber, s.name, s.marks);
    }

    fclose(fp);
}

// Search student
void searchStudent(void) {
    struct Student s;
    int roll;
    int found = 0;
    FILE *fp;

    if (!readStudentInteger("\nEnter Roll Number to search: ", &roll)) {
        printf("Invalid input!\n");
        return;
    }

    fp = fopen(FILE_NAME, "r");

    if (fp == NULL) {
        printf("No records found!\n");
        return;
    }

    while (fscanf(fp, "%d|%49[^|]|%f",
                  &s.rollNumber, s.name, &s.marks) == 3) {
        if (s.rollNumber == roll) {
            printf("\nStudent Found!\n");
            printf("Roll Number: %d\n", s.rollNumber);
            printf("Name: %s\n", s.name);
            printf("Marks: %.2f\n", s.marks);
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("\nStudent not found!\n");
    }

    fclose(fp);
}

// Delete student using a temporary file and backup
void deleteStudent(void) {
    struct Student s;
    int roll;
    int found = 0;
    FILE *fp;
    FILE *temp;

    if (!readStudentInteger("\nEnter Roll Number to delete: ", &roll)) {
        printf("Invalid input!\n");
        return;
    }

    fp = fopen(FILE_NAME, "r");

    if (fp == NULL) {
        printf("No records found!\n");
        return;
    }

    temp = fopen(TEMP_FILE, "w");

    if (temp == NULL) {
        printf("Unable to create temporary file!\n");
        fclose(fp);
        return;
    }

    while (fscanf(fp, "%d|%49[^|]|%f",
                  &s.rollNumber, s.name, &s.marks) == 3) {
        if (s.rollNumber == roll) {
            found = 1;
        } else {
            fprintf(temp, "%d|%s|%.2f\n",
                    s.rollNumber, s.name, s.marks);
        }
    }

    fclose(fp);

    if (fclose(temp) != 0) {
        printf("Error writing temporary file!\n");
        remove(TEMP_FILE);
        return;
    }

    if (!found) {
        remove(TEMP_FILE);
        printf("Student not found!\n");
        return;
    }

    remove(BACKUP_FILE);

    if (rename(FILE_NAME, BACKUP_FILE) != 0) {
        printf("Unable to back up original records!\n");
        remove(TEMP_FILE);
        return;
    }

    if (rename(TEMP_FILE, FILE_NAME) != 0) {
        printf("Unable to save updated records!\n");

        if (rename(BACKUP_FILE, FILE_NAME) != 0) {
            printf("WARNING: Original records remain in students_backup.txt\n");
        }

        return;
    }

    printf("Student deleted successfully!\n");
}

// Student manager menu
void studentManager(void) {
    int choice;

    do {
        printf("\n=================================\n");
        printf("     STUDENT RECORD MANAGER\n");
        printf("=================================\n");
        printf("1. Add Student\n");
        printf("2. View All Students\n");
        printf("3. Search Student\n");
        printf("4. Delete Student\n");
        printf("0. Back to Main Menu\n");

        if (!readStudentInteger("\nEnter your choice: ", &choice)) {
            printf("Invalid input! Enter a number.\n");
            continue;
        }

        switch (choice) {
            case 1:
                addStudent();
                break;
            case 2:
                viewStudents();
                break;
            case 3:
                searchStudent();
                break;
            case 4:
                deleteStudent();
                break;
            case 0:
                printf("Returning to Main Menu...\n");
                break;
            default:
                printf("Invalid choice!\n");
        }

    } while (choice != 0);
}