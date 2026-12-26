#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define INPUT_SIZE 100
// Function declarations
void displayMenu(void);
void calculator(void);
void arrayAnalyzer(void);
void stringUtility(void);
void pointerUtility(void);
void studentManager(void);
// Safely read an integer from the user
int readInteger(const char *message, int *value) {
    char input[INPUT_SIZE];
    char extra;

    printf("%s", message);

    if (fgets(input, sizeof(input), stdin) == NULL) {
        return 0;
    }

    // Reject input that does not fit in the buffer
    if (strchr(input, '\n') == NULL && !feof(stdin)) {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) {
        }
        return 0;
    }

    // Accept an integer only, with optional surrounding spaces
    if (sscanf(input, " %d %c", value, &extra) != 1) {
        return 0;
    }

    return 1;
}

int main(void) {
    int choice;

    do {
        displayMenu();

        if (!readInteger("\nEnter your choice: ", &choice)) {
            printf("\nInvalid input! Please enter a number.\n");
            continue;
        }

        switch (choice) {
            case 1:
                calculator();
                break;

            case 2:
                arrayAnalyzer();
                break;

            case 3:
                stringUtility();
                break;

            case 4:
                pointerUtility();
                break;

            case 5:
                studentManager();
                break;

            case 0:
                printf("\nThank you for using C Utility Toolkit!\n");
                break;

            default:
                printf("\nInvalid choice! Try again.\n");
        }

    } while (choice != 0);

    return 0;
}

void displayMenu(void) {
    printf("\n=================================\n");
    printf("       C UTILITY TOOLKIT\n");
    printf("=================================\n");
    printf("1. Calculator Utility\n");
    printf("2. Array Analyzer\n");
    printf("3. String Utility\n");
    printf("4. Pointer Utility\n");
    printf("5. Student Record Manager\n");
    printf("0. Exit\n");
}