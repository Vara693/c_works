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

    int i = 0;
    while (i < strlen(domain)) {
        if (email[strlen(email) - strlen(domain) + i] != domain[i])
            return 0;
        i++;
    }
    return 1;
}

int is_valid_email(const char *email) {
    int len = strlen(email);
    int i = 0;
    int at_pos = -1;

    while (i < len) {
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
        if (i > 0 && (email[i] == '.' || email[i] == '_') &&
            (email[i - 1] == '.' || email[i - 1] == '_')) {
            return 0; 
        }
        i++;
    }

    if (!isalnum(email[0]) || !isalnum(email[at_pos - 1])) {
        return 0;
    }

    const char *domain = email + at_pos + 1;
    int domain_len = strlen(domain);

    if (domain_len < 3) return 0; 

    char *dot = strchr(domain, '.');
    if (!dot) return 0;

    if (dot == domain || dot == domain + domain_len - 1) return 0;

    for (i = 0; i < domain_len; i++) {
        if (!isalnum(domain[i]) && domain[i] != '.' && domain[i] != '-') {
            return 0;
        }
    }

    return 1; 
}


// Update functions 
void update_name(Student *s) {
    int valid = 0;
    while (valid == 0) {
        printf("Enter new name: ");
        fgets(s->name, sizeof(s->name), stdin);
        s->name[strcspn(s->name, "\n")] = '\0';
        if (is_all_alpha(s->name)) valid = 1;
        else printf("Use only alphabets.\n");
    }
}

void update_roll(Student *s, Student students[], int count, int index) {
    int valid = 0;
    while (valid == 0) {
        char temp[20];
        printf("Enter new roll no: ");
        fgets(temp, sizeof(temp), stdin);
        temp[strcspn(temp, "\n")] = '\0';

        char *endptr;
        long r = strtol(temp, &endptr, 10);
        if (*endptr != '\0' || r <= 0) {
            printf("Invalid roll number.\n");
        } else {
            int unique = 1;
            int j = 0;
            while (j < count) {
                if (j != index && students[j].roll_no == r) {
                    unique = 0;
                }
                j++;
            }
            if (unique == 0) printf("Roll number already exists.\n");
            else {
                s->roll_no = (int)r;
                valid = 1;
            }
        }
    }
}

void update_prn(Student *s, Student students[], int count, int index) {
    int valid = 0;
    while (valid == 0) {
        char temp[20];
        printf("Enter new PRN (8 digits): ");
        fgets(temp, sizeof(temp), stdin);
        temp[strcspn(temp, "\n")] = '\0';
        if (is_valid_number(temp, 8) && temp[0] == '1') {
            int prn = atoi(temp);
            int unique = 1;
            int j = 0;
            while (j < count) {
                if (j != index && students[j].prn == prn) {
                    unique = 0;
                }
                j++;
            }
            if (unique == 0) printf("PRN already exists.\n");
            else {
                s->prn = prn;
                valid = 1;
            }
        } else {
            printf("Invalid PRN.\n");
        }
    }
}

void update_mob(Student *s, Student students[], int count, int index) {
    int valid = 0;
    while (valid == 0) {
        char temp[20];
        printf("Enter new Mobile: ");
        fgets(temp, sizeof(temp), stdin);
        temp[strcspn(temp, "\n")] = '\0';
        if (is_valid_number(temp, 10) && (temp[0] >= '6' && temp[0] <= '9')) {
            unsigned long long mob = strtoull(temp, NULL, 10);
            int unique = 1;
            int j = 0;
            while (j < count) {
                if (j != index && students[j].mob == mob) {
                    unique = 0;
                }
                j++;
            }
            if (unique == 0) printf("Mobile already exists.\n");
            else {
                s->mob = mob;
                valid = 1;
            }
        } else printf("Invalid mobile number.\n");
    }
}

void update_email(Student *s, Student students[], int count, int index) {
    int valid = 0;
    while (valid == 0) {
        char temp[50];
        printf("Enter new Email: ");
        fgets(temp, sizeof(temp), stdin);
        temp[strcspn(temp, "\n")] = '\0';
        if (is_valid_email(temp)) {
            int unique = 1;
            int j = 0;
            while (j < count) {
                if (j != index && strcmp(students[j].email, temp) == 0) {
                    unique = 0;
                }
                j++;
            }
            if (unique == 0) printf("Email already exists.\n");
            else {
                strcpy(s->email, temp);
                valid = 1;
            }
        } else printf("Invalid email.\n");
    }
}

// Insert new student
void input_student(Student *s, Student students[], int count) {
    update_name(s);
    update_roll(s, students, count, -1);
    update_prn(s, students, count, -1);
    update_mob(s, students, count, -1);
    update_email(s, students, count, -1);
}

int main() {
    int num, count = 0;
    Student students[max_stu];

    printf("Enter the number of students (<= %d): ", max_stu);
    if(scanf("%d", &num) != 1 || num <= 0 || num > max_stu){
        printf("Invalid input. Restart program.\n");
        return 1;
    }
    while (getchar() != '\n');

    int menu_exit = 0;
    while (menu_exit == 0) {
        int menu_choice;
        printf("\nMain Menu:\n");
        printf("1. Insert at End\n2. Insert After Roll No\n3. Update Student\n4. Delete Student\n5. Search Student\n6. Display All\n7. Quit\nChoice: ");
        if (scanf("%d", &menu_choice) != 1) {
            printf("Invalid input.\n");
            while (getchar() != '\n');
        } else {
            while (getchar() != '\n');

            if (menu_choice == 1) { // inssert
                if (count < num) {
                    input_student(&students[count], students, count);
                    count++;
                    printf("Student added.\n");
                } else printf("Limit reached.\n");

            } else if (menu_choice == 2) { //insert in between
                if (count < num) {
                    int r, idx = -1;
                    printf("Insert after which roll no? ");
                    if (scanf("%d", &r) == 1) {
                        while (getchar() != '\n');
                        int i = 0;
                        while (i < count) {
                            if (students[i].roll_no == r) idx = i;
                            i++;
                        }
                        if (idx == -1) printf("Roll number not found.\n");
                        else {
                            int j = count;
                            while (j > idx + 1) {
                                students[j] = students[j-1];
                                j--;
                            }
                            input_student(&students[idx+1], students, count);
                            count++;
                            printf("Student inserted.\n");
                        }
                    } else {
                        printf("Invalid input.\n");
                        while (getchar() != '\n');
                    }
                } else printf("Limit reached.\n");

            } else if (menu_choice == 3) { // update
                int r;
                printf("Enter roll no of desired student to update: ");
                if (scanf("%d", &r) == 1) {
                    while (getchar() != '\n');
                    int i = 0, idx = -1;
                    while (i < count) {
                        if (students[i].roll_no == r) idx = i;
                        i++;
                    }
                    if (idx == -1) printf("Not found.\n");
                    else {
                        int choice = 0;
                        while (choice != 7) {
                            printf("\nUpdate Menu:\n");
                            printf("1. Name\n2. Roll No\n3. PRN\n4. Mobile\n5. Email\n6. All\n7. Done\nChoice: ");
                            if (scanf("%d", &choice) == 1) {
                                while (getchar() != '\n');
                                if (choice == 1) update_name(&students[idx]);
                                else if (choice == 2) update_roll(&students[idx], students, count, idx);
                                else if (choice == 3) update_prn(&students[idx], students, count, idx);
                                else if (choice == 4) update_mob(&students[idx], students, count, idx);
                                else if (choice == 5) update_email(&students[idx], students, count, idx);
                                else if (choice == 6) {
                                    update_name(&students[idx]);
                                    update_roll(&students[idx], students, count, idx);
                                    update_prn(&students[idx], students, count, idx);
                                    update_mob(&students[idx], students, count, idx);
                                    update_email(&students[idx], students, count, idx);
                                }
                            } else {
                                printf("Invalid input.\n");
                                while (getchar() != '\n');
                            }
                        }
                    }
                } else {
                    printf("Invalid input.\n");
                    while (getchar() != '\n');
                }

            } else if (menu_choice == 4) { // delete
                int r;
                printf("Enter roll no to delete: ");
                if (scanf("%d", &r) == 1) {
                    while (getchar() != '\n');
                    int i = 0, idx = -1;
                    while (i < count) {
                        if (students[i].roll_no == r) idx = i;
                        i++;
                    }
                    if (idx == -1) printf("Not found.\n");
                    else {
                        int j = idx;
                        while (j < count-1) {
                            students[j] = students[j+1];
                            j++;
                        }
                        count--;
                        printf("Deleted.\n");
                    }
                } else {
                    printf("Invalid input.\n");
                    while (getchar() != '\n');
                }

            } else if (menu_choice == 5) { // search
                int exit_search = 0;
                while (exit_search == 0) {
                    int sc;
                    printf("\nSearch Menu (6=quit):\n");
                    printf("1. Name\n2. Roll No\n3. PRN\n4. Mobile\n5. Email\n6. Quit\nChoice: ");
                    if (scanf("%d", &sc) != 1) {
                        printf("Invalid.\n");
                        while (getchar() != '\n');
                    } else {
                        while (getchar() != '\n');
                        int found = 0;
                        if (sc == 1) {
                            char nm[50]; printf("Enter name: ");
                            fgets(nm, sizeof(nm), stdin); nm[strcspn(nm, "\n")] = '\0';
                            int i=0; while (i<count) { if(strcmp(students[i].name,nm)==0){ print_student(&students[i]); found=1;} i++; }
                        } else if (sc == 2) {
                            int r; printf("Enter roll: ");
                            if (scanf("%d",&r)==1){int i=0; while(i<count){ if(students[i].roll_no==r){print_student(&students[i]);found=1;} i++;}} else {printf("Invalid.\n");while(getchar()!='\n');}
                        } else if (sc == 3) {
                            int p; printf("Enter PRN: ");
                            if (scanf("%d",&p)==1){int i=0; while(i<count){ if(students[i].prn==p){print_student(&students[i]);found=1;} i++;}} else {printf("Invalid.\n");while(getchar()!='\n');}
                        } else if (sc == 4) {
                            unsigned long long m; printf("Enter mobile: ");
                            if (scanf("%llu",&m)==1){int i=0; while(i<count){ if(students[i].mob==m){print_student(&students[i]);found=1;} i++;}} else {printf("Invalid.\n");while(getchar()!='\n');}
                        } else if (sc == 5) {
                            char em[50]; printf("Enter email: ");
                            fgets(em,sizeof(em),stdin); em[strcspn(em,"\n")]='\0';
                            int i=0; while(i<count){ if(strcmp(students[i].email,em)==0){print_student(&students[i]);found=1;} i++; }
                        } else if (sc == 6) exit_search=1;
                        else printf("Invalid.\n");

                        if (found==0 && sc>=1 && sc<=5) printf("No record found.\n");
                    }
                }

            } else if (menu_choice == 6) { // display all
                if (count==0) printf("No students.\n");
                else {
                    int i=0;
                    while (i<count) {
                        printf("\n--- Student %d ---\n", i+1);
                        print_student(&students[i]);
                        i++;
                    }
                }

            } else if (menu_choice == 7) {
                printf("Thanks!\n");
                menu_exit = 1;
            } else printf("Invalid choice.\n");
        }
    }
    return 0;
}
