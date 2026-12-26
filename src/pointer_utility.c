#include <stdio.h>
void displayPointer(void) {
    int number = 100;
    int *ptr = &number;
 printf("\n========== POINTER DISPLAY ==========\n");
    printf("Value of number: %d\n", number);
    printf("Address of number: %p\n", (void *)&number);
    printf("Value stored in pointer: %p\n", (void *)ptr);
    printf("Value accessed through pointer: %d\n", *ptr);
}
void swapNumbers(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}
long long pointerSum(int *a, int *b) {
    return (long long)*a + *b;
}

void pointerUtility(void) {
    int choice;
    int first;
    int second;

    do {
        printf("\n========== POINTER UTILITY ==========\n");
        printf("1. Display Pointer Information\n");
        printf("2. Swap Two Numbers\n");
        printf("3. Add Two Numbers Using Pointers\n");
        printf("0. Back to Main Menu\n");

        printf("\nEnter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input!\n");
            return;
        }

        switch (choice) {
            case 1:
                displayPointer();
                break;

            case 2:
                printf("Enter two numbers: ");

                if (scanf("%d %d", &first, &second) != 2) {
                    printf("Invalid input!\n");
                    return;
                }

                swapNumbers(&first, &second);

                printf("After swapping:\n");
                printf("First number: %d\n", first);
                printf("Second number: %d\n", second);
                break;

            case 3:
                printf("Enter two numbers: ");

                if (scanf("%d %d", &first, &second) != 2) {
                    printf("Invalid input!\n");
                    return;
                }

                printf("Sum = %lld\n", pointerSum(&first, &second));
                break;

            case 0:
                printf("Returning to Main Menu...\n");
                break;

            default:
                printf("Invalid choice!\n");
        }

    } while (choice != 0);
}