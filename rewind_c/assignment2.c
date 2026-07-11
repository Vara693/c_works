#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define max_stu 100

typedef struct {
    char name[50];
    int roll_no;
    int prn;
    unsigned long long mob;
    char email[50];
} Student;

int valid_length(unsigned long long n);
void print_student(const Student *s);

int main() {
    int num, count = 0;
    char choice;
    Student students[max_stu];

    printf("Enter the number of students (<= %d): ", max_stu);
    if (scanf("%d", &num) != 1 || num <= 0 || num > max_stu) {
        printf("Invalid input. Please restart and enter a valid integer within limit.\n");
        return 1;
    }
    while (getchar() != '\n'); // clear buffer

    int end_input = 0;
    while (end_input == 0) {
        printf("Enter 'C' to continue or 'Q' to quit: ");
        scanf(" %c", &choice);
        while (getchar() != '\n');

        if (choice == 'Q') {
            printf("Thanks!\n");
            end_input = 1;
        } else if (choice == 'C') {
            if (count < num) {
                Student *s = &students[count];
                int valid = 1;

                // Name
                printf("Name: ");
                fgets((*s).name, sizeof((*s).name), stdin);
                (*s).name[strcspn((*s).name, "\n")] = '\0';

                int i = 0;
                while ((*s).name[i] != '\0') {
                    if (!isalpha((*s).name[i])) {
                        valid = 0;
                    }
                    i++;
                }
                if (valid == 0) {
                    printf("Use only alphabets.\n");
                }

                // Roll number
                if (valid == 1) {
                    printf("Roll No: ");
                    char temp[20];
                    fgets(temp, sizeof(temp), stdin);
                    if (scanf(temp, "%d", &(*s).roll_no) != 1 || (*s).roll_no <= 0) {
                        printf("Invalid roll number.\n");
                        valid = 0;
                    }
                }
                if (valid == 1) {
                    int unique = 1;
                    int j = 0;
                    while (j < count) {
                        if (students[j].roll_no == (*s).roll_no) {
                            unique = 0;
                        }
                        j++;
                    }
                    if (unique == 0) {
                        printf("Roll number already exists.\n");
                        valid = 0;
                    }
                }

                // PRN
                if (valid == 1) {
                    printf("PRN (8 digits): ");
                    char temp[20];
                    fgets(temp, sizeof(temp), stdin);
                    if (sscanf(temp, "%d", &(*s).prn) != 1 || valid_length((*s).prn) != 8) {
                        printf("Invalid PRN.\n");
                        valid = 0;
                    }
                }
                if (valid == 1) {
                    int unique = 1;
                    int j = 0;
                    while (j < count) {
                        if (students[j].prn == (*s).prn) {
                            unique = 0;
                        }
                        j++;
                    }
                    if (unique == 0) {
                        printf("PRN already exists.\n");
                        valid = 0;
                    }
                }

                // Mobile
                if (valid == 1) {
                    printf("Mobile (10-digit, starts with 6-9): ");
                    char temp[30];
                    fgets(temp, sizeof(temp), stdin);
                    if (sscanf(temp, "%llu", &(*s).mob) != 1 || (*s).mob < 6000000000 || (*s).mob > 9999999999) {
                        printf("Invalid mobile number.\n");
                        valid = 0;
                    }
                }
                if (valid == 1) {
                    int unique = 1;
                    int j = 0;
                    while (j < count) {
                        if (students[j].mob == (*s).mob) {
                            unique = 0;
                        }
                        j++;
                    }
                    if (unique == 0) {
                        printf("Mobile number already exists.\n");
                        valid = 0;
                    }
                }

                // Email
                if (valid == 1) {
                    printf("Email: ");
                    fgets((*s).email, sizeof((*s).email), stdin);
                    (*s).email[strcspn((*s).email, "\n")] = '\0';

                    char *at = strchr((*s).email, '@');
                    char *dot = strrchr((*s).email, '.');

                    if (!(isalnum((*s).email[0])) || at == NULL || dot == NULL || at > dot || dot - at <= 1) {
                        printf("Invalid email format.\n");
                        valid = 0;
                    }
                }
                if (valid == 1) {
                    int unique = 1;
                    int j = 0;
                    while (j < count) {
                        if (strcmp(students[j].email, (*s).email) == 0) {
                            unique = 0;
                        }
                        j++;
                    }
                    if (unique == 0) {
                        printf("Email already exists.\n");
                        valid = 0;
                    }
                }

                if (valid == 1) {
                    printf("Entry successful!\n");
                    count++;
                }

            } else {
                printf("Maximum number of students reached.\n");
                end_input = 1;
            }

        } else {
            printf("Invalid choice. Enter 'C' or 'Q'.\n");
        }
    }

    // Search Section
    int exit_search = 0;
    while (exit_search == 0) {
        int search_choice;
        printf("\nSearch menu (6 to quit):\n");
        printf("1. By Name\n2. By Roll No\n3. By PRN\n4. By Mobile\n5. By Email\n6. Quit\nChoice: ");
        if (scanf("%d", &search_choice) != 1) {
            printf("Invalid input.\n");
            while (getchar() != '\n');
        } else {
            while (getchar() != '\n');
            int found = 0;

            if (search_choice == 1) {
                char name[50];
                printf("Enter name: ");
                fgets(name, sizeof(name), stdin);
                name[strcspn(name, "\n")] = '\0';

                int i = 0;
                while (i < count) {
                    if (strcmp(students[i].name, name) == 0) {
                        print_student(&students[i]);
                        found = 1;
                    }
                    i++;
                }

            } else if (search_choice == 2) {
                int roll;
                printf("Enter roll no: ");
                if (scanf("%d", &roll) == 1) {
                    int i = 0;
                    while (i < count) {
                        if (students[i].roll_no == roll) {
                            print_student(&students[i]);
                            found = 1;
                        }
                        i++;
                    }
                } else {
                    printf("Invalid input.\n");
                    while (getchar() != '\n');
                }

            } else if (search_choice == 3) {
                int p;
                printf("Enter PRN: ");
                if (scanf("%d", &p) == 1) {
                    int i = 0;
                    while (i < count) {
                        if (students[i].prn == p) {
                            print_student(&students[i]);
                            found = 1;
                        }
                        i++;
                    }
                } else {
                    printf("Invalid input.\n");
                    while (getchar() != '\n');
                }

            } else if (search_choice == 4) {
                unsigned long long m;
                printf("Enter Mobile No: ");
                if (scanf("%llu", &m) == 1) {
                    int i = 0;
                    while (i < count) {
                        if (students[i].mob == m) {
                            print_student(&students[i]);
                            found = 1;
                        }
                        i++;
                    }
                } else {
                    printf("Invalid input.\n");
                    while (getchar() != '\n');
                }

            } else if (search_choice == 5) {
                char mail[50];
                printf("Enter Email: ");
                fgets(mail, sizeof(mail), stdin);
                mail[strcspn(mail, "\n")] = '\0';

                int i = 0;
                while (i < count) {
                    if (strcmp(students[i].email, mail) == 0) {
                        print_student(&students[i]);
                        found = 1;
                    }
                    i++;
                }

            } else if (search_choice == 6) {
                printf("Thanks!\n");
                exit_search = 1;
            } else {
                printf("Invalid option. Try again.\n");
            }

            if (found == 0 && search_choice >= 1 && search_choice <= 5) {
                printf("No record found.\n");
            }
        }
    }

    return 0;
}

int valid_length(unsigned long long n) {
    int len = 0;
    while (n > 0) {
        n /= 10;
        len++;
    }
    return len;
}

void print_student(const Student *s) {
    printf("Name   : %s\n", (*s).name);
    printf("Roll No: %d\n", (*s).roll_no);
    printf("PRN    : %d\n", (*s).prn);
    printf("Mobile : %llu\n", (*s).mob);
    printf("Email  : %s\n", (*s).email);
}
