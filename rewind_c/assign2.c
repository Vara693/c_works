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

int is_all_alpha(const char *s) {
    int i = 0;
    while (s[i] != '\0') {
        if (!isalpha(s[i]) && s[i] != ' '){
            return 0;
        }
        i++;
    }
    return 1;
}

int is_valid_number(const char *s, int length_required) {
    int i = 0;
    while (s[i] != '\0') {
        if (!isdigit(s[i])) return 0;
        i++;
    }
    return i == length_required;
}

void print_student(const Student *s) {
    printf("Name   : %s\n", s->name);
    printf("Roll No: %d\n", s->roll_no);
    printf("PRN    : %d\n", s->prn);
    printf("Mobile : %llu\n", s->mob);
    printf("Email  : %s\n", s->email);
}

int end_email_part(const char *email, const char *domain) {

    if (strlen(email) <= strlen(domain))
        return 0;

    for (int i = 0; i < strlen(domain); i++) {
        if (email[strlen(email) - strlen(domain) + i] != domain[i])
            return 0;
    }
    return 1;
}

int is_valid_email(const char *email) {
    int i = 0;
    int at_pos = -1;
    while (i < strlen(email)) {
        if (email[i] == '@') {
            at_pos = i;
        }
        i++;
    }

    if(at_pos == -1) {
        return 0;
    }

    i = 0;
    while (i < at_pos) {
        if (!isalnum(email[i]) && email[i] != '.' && email[i] != '_') {
            return 0;
        }
        if (i > 0 && (email[i] == '.' || email[i] == '_') && (email[i - 1] == '.' || email[i - 1] == '_')) {
            return 0;
        }
        i++;
    }

    if (!isalnum(email[0]) || !isalnum(email[at_pos - 1])) {
        return 0;
    }

    if (end_email_part(email, "@gmail.com") || end_email_part(email, "@vit.edu")){
        return 1;
    }

    return 0;
}


int main() {
    int num, count = 0;
    char choice;
    Student students[max_stu];

    printf("Enter the number of students (<= %d): ", max_stu);
    if(scanf("%d", &num) != 1 || num <= 0 || num > max_stu){
        printf("Invalid input. Please restart and enter a valid integer within limit.\n");
        return 1;
    }
    while (getchar() != '\n');

    int end_input = 0;
    while (end_input == 0) {
        printf("Enter 'C' to continue or 'Q' to quit: ");
        scanf(" %c", &choice);
        while (getchar() != '\n');

        if(choice == 'Q') {
            printf("Thanks!\n");
            end_input = 1;
        } else if (choice == 'C') {
            if (count < num) {
                Student *s = &students[count];
                
                int valid_name = 0;
                while (valid_name == 0) {
                    printf("Name: ");
                    fgets(s->name, sizeof(s->name), stdin);
                    s->name[strcspn(s->name, "\n")] = '\0';
                    if (!is_all_alpha(s->name)) {
                        printf("Use only alphabets.\n");
                    } else {
                        valid_name = 1;
                    }
                }

                int valid_roll = 0;
                while (valid_roll == 0) {
                    char temp[20];
                    printf("Roll No: ");
                    fgets(temp, sizeof(temp), stdin);
                    temp[strcspn(temp, "\n")] = '\0';

                    char *endptr;
                    long r = strtol(temp, &endptr, 10);
                    
                    if (*endptr != '\0' || r <= 0) {
                        printf("Invalid roll number.\n");
                    } else {
                        s->roll_no = (int)r;
                        int j = 0;
                        int unique = 1;
                        while (j < count) {
                            if (students[j].roll_no == s->roll_no) {
                                unique = 0;
                            }
                            j++;
                        }
                        if (unique == 0) {
                            printf("Roll number already exists.\n");
                        } else {
                            valid_roll = 1;
                        }
                    }
                }

                int valid_prn = 0;
                while (valid_prn == 0) {
                    char temp[20];
                    printf("PRN (8 digits): ");
                    fgets(temp, sizeof(temp), stdin);
                    temp[strcspn(temp, "\n")] = '\0';
                    if (is_valid_number(temp, 8) && temp[0] == '1') {
                        s->prn = atoi(temp);
                        int j = 0;
                        int unique = 1;
                        while (j < count) {
                            if (students[j].prn == s->prn) {
                                unique = 0;
                            }
                            j++;
                        }
                        if (unique == 0) {
                            printf("PRN already exists.\n");
                        } else {
                            valid_prn = 1;
                        }
                    } else {
                        printf("Invalid PRN.\n");
                    }
                }

                int valid_mob = 0;
                while (valid_mob == 0) {
                    char temp[30];
                    printf("Mobile: ");
                    fgets(temp, sizeof(temp), stdin);
                    temp[strcspn(temp, "\n")] = '\0';
                    if (is_valid_number(temp, 10) && (temp[0] >= '6' && temp[0] <= '9')) {
                        s->mob = strtoull(temp, NULL, 10);
                        int j = 0;
                        int unique = 1;
                        while (j < count) {
                            if (students[j].mob == s->mob) {
                                unique = 0;
                            }
                            j++;
                        }
                        if (unique == 0) {
                            printf("Mobile number already exists.\n");
                        } else {
                            valid_mob = 1;
                        }
                    } else {
                        printf("Invalid mobile number.\n");
                    }
                }

                //Email
                int valid_email = 0;
                while (valid_email == 0) {
                    printf("Email: ");
                    fgets(s->email, sizeof(s->email), stdin);
                    s->email[strcspn(s->email, "\n")] = '\0';
                    int at = 0;
                    int i = 0;
                    int valid_chars = 1;
                    while (s->email[i] != '\0') {
                        if (s->email[i] == '@') at++;
                        i++;
                    }

                    if (!is_valid_email(s->email)) {
                        valid_chars = 0;
                    }
                    
                    if (!isalnum(s->email[0]) || at != 1 || valid_chars == 0) {
                        printf("Invalid email format or contains forbidden special characters.\n");
                    } else {
                        int j = 0;
                        int unique = 1;
                        while (j < count) {
                            if (strcmp(students[j].email, s->email) == 0) {
                                unique = 0;
                            }
                            j++;
                        }
                        if (unique == 0) {
                            printf("Email already exists.\n");
                        } else {
                            valid_email = 1;
                        }
                    }
                }

                printf("Entry successful!\n");
                count++;

            } else {
                printf("Maximum number of students reached.\n");
                end_input = 1;
            }

        } else {
            printf("Invalid choice. Enter 'C' or 'Q'.\n");
        }
    }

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