#include <stdio.h>
#include <string.h>
#include <ctype.h>
#define MAX_LENGTH 200
void stringUtility(void) {
    char str[MAX_LENGTH];
    char reversed[MAX_LENGTH];
    int length;
    int i;
    int isPalindrome = 1;
    int vowels = 0;
    int consonants = 0;
    printf("\n========== STRING UTILITY ==========\n");
    printf("Enter a string: ");

    if (fgets(str, sizeof(str), stdin) == NULL) {
        printf("Unable to read input!\n");
        return;
    }

    // Check whether the input fits in the buffer
    length = (int)strlen(str);

    if (length > 0 && str[length - 1] == '\n') {
        str[--length] = '\0';
    } else if (!feof(stdin)) {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) {
        }
        printf("Input is too long! Maximum length is %d characters.\n",
               MAX_LENGTH - 1);
        return;
    }

    if (length == 0) {
        printf("Empty string is not allowed!\n");
        return;
    }

    // Display length
    printf("\nString length: %d\n", length);

    // Reverse the string
    for (i = 0; i < length; i++) {
        reversed[i] = str[length - 1 - i];
    }
    reversed[length] = '\0';

    printf("Reversed string: %s\n", reversed);

    // Count vowels and consonants
    for (i = 0; i < length; i++) {
        unsigned char ch = (unsigned char)str[i];

        if (isalpha(ch)) {
            ch = (unsigned char)tolower(ch);

            if (ch == 'a' || ch == 'e' || ch == 'i' ||
                ch == 'o' || ch == 'u') {
                vowels++;
            } else {
                consonants++;
            }
        }
    }

    printf("Vowels: %d\n", vowels);
    printf("Consonants: %d\n", consonants);

    // Check palindrome, ignoring spaces and punctuation
    {
        int left = 0;
        int right = length - 1;

        while (left < right) {
            while (left < right &&
                   !isalnum((unsigned char)str[left])) {
                left++;
            }

            while (left < right &&
                   !isalnum((unsigned char)str[right])) {
                right--;
            }

            if (tolower((unsigned char)str[left]) !=
                tolower((unsigned char)str[right])) {
                isPalindrome = 0;
                break;
            }

            left++;
            right--;
        }
    }

    if (isPalindrome) {
        printf("Palindrome: Yes\n");
    } else {
        printf("Palindrome: No\n");
    }
printf("\n====================================\n");
}