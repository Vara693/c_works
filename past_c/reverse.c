#include <stdio.h>
#include <string.h>

void findLength(char *str) {
    int length = 0;
    while (*str != '\0') {
        length++;
        str++;
    }
    printf("Length of the string: %d\n", length);
}

void copyString(char *source, char *destination) {
    while (*source != '\0') {
        *destination = *source;
        source++;
        destination++;
    }
    *destination = '\0';
}

int main() {
    char str1[100], str2[100];
    int choice;

    printf("Enter a string: ");
    gets(str1);

    while (1) {
        printf("\nMenu:\n");
        printf("1. Find Length of the String\n");
        printf("2. Copy String and Print Both Strings\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                findLength(str1);
                break;
            case 2:
                copyString(str1, str2);
                printf("Original String: %s\n", str1);
                printf("Copied String: %s\n", str2);
                break;
            case 3:
                return 0;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }
}

