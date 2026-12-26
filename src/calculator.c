#include <stdio.h>
double add(double a, double b) {
    return a + b;
}

double subtract(double a, double b) {
    return a - b;
}

double multiply(double a, double b) {
    return a * b;
}

double divide(double a, double b) {
    return a / b;
}

void calculator() {
    int choice;
    double num1, num2;

    do {
        printf("\n===== CALCULATOR =====\n");
        printf("1. Addition\n");
        printf("2. Subtraction\n");
        printf("3. Multiplication\n");
        printf("4. Division\n");
        printf("0. Back to Main Menu\n");

        printf("\nEnter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input!\n");
            return;
        }

        if (choice == 0) {
            break;
        }

        if (choice < 1 || choice > 4) {
            printf("Invalid choice!\n");
            continue;
        }

        printf("Enter two numbers: ");

        if (scanf("%lf %lf", &num1, &num2) != 2) {
            printf("Invalid number input!\n");
            return;
        }

        switch (choice) {
            case 1:
                printf("Result: %.2lf\n", add(num1, num2));
                break;

            case 2:
                printf("Result: %.2lf\n", subtract(num1, num2));
                break;

            case 3:
                printf("Result: %.2lf\n", multiply(num1, num2));
                break;

            case 4:
                if (num2 == 0) {
                    printf("Error: Cannot divide by zero!\n");
                } else {
                    printf("Result: %.2lf\n", divide(num1, num2));
                }
                break;
        }

    } while (choice != 0);
}