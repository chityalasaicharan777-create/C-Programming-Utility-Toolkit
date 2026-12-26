
#include <stdio.h>
#include <limits.h>

#define MAX_SIZE 100

void arrayAnalyzer(void) {
    int arr[MAX_SIZE];
    int n;
    int i;
    int min;
    int max;
    long long sum = 0;
    double average;

    printf("\n========== ARRAY ANALYZER ==========\n");

    printf("Enter number of elements (1-%d): ", MAX_SIZE);

    if (scanf("%d", &n) != 1) {
        printf("Invalid input! Please enter a number.\n");
        return;
    }

    if (n < 1 || n > MAX_SIZE) {
        printf("Invalid size! Enter between 1 and %d.\n", MAX_SIZE);
        return;
    }

    printf("\nEnter %d elements:\n", n);

    for (i = 0; i < n; i++) {
        printf("Element %d: ", i + 1);

        if (scanf("%d", &arr[i]) != 1) {
            printf("Invalid element! Please enter integers only.\n");
            return;
        }
    }

    min = arr[0];
    max = arr[0];

    for (i = 0; i < n; i++) {
        sum += arr[i];

        if (arr[i] < min) {
            min = arr[i];
        }

        if (arr[i] > max) {
            max = arr[i];
        }
    }

    average = (double)sum / n;

    printf("\n========== ANALYSIS RESULT ==========\n");

    printf("Elements: ");
    for (i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }

    printf("\nSum: %lld\n", sum);
    printf("Average: %.2f\n", average);
    printf("Minimum: %d\n", min);
    printf("Maximum: %d\n", max);

    printf("\n====================================\n");
}
