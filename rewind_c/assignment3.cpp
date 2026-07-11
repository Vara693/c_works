#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

typedef struct Student {
    char name[50];
    int roll_no;
    int prn;
    unsigned long long mob;
    char email[50];
    struct Student* next;
} Student;

Student* head = NULL;

int is_all_alpha(const char *s) {
    for (int i = 0; s[i] != '\0'; i++) {
        if (!isalpha(s[i]) && s[i] != ' ') return 0;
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

int is_valid_email(const char *email) {
    if (!email || !*email || strlen(email) < 9) return 0;

    int at_count = 0;
    int at_pos = -1;
    int len = strlen(email);

    for (int i = 0; i < len; i++) {
        if (email[i] == '@') {
            at_count++;
            at_pos = i;
        }
    }

    if (at_count != 1 || at_pos == 0 || at_pos == len - 1) return 0;

    for (int i = 0; i < at_pos; i++) {
        char c = email[i];
        if (!(isalnum(c) || c == '.' || c == '_')) return 0;
        if (i > 0 && (c == '.' || c == '_') && (email[i - 1] == '.' || email[i - 1] == '_')) return 0;
    }
    
    if (!isalnum(email[0]) || !isalnum(email[at_pos - 1])) return 0;

    const char *domain = email + at_pos + 1;
    char *dot = strrchr(domain, '.');
    if (!dot || dot == domain || dot == domain + strlen(domain) - 1) return 0;

    const char *tld = dot + 1;
    if (strlen(tld) < 2) return 0;
    for (int i = 0; tld[i]; i++) {
        if (!isalpha(tld[i])) return 0;
    }

    return 1;
}

Student* find_student(int type, void* key) {
    Student* current = head;
    int found = 0;
    
    while (current != NULL && !found) {
        switch (type) {
            case 1: found = (current->roll_no == *(int*)key); break;
            case 2: found = (current->prn == *(int*)key); break;
            case 3: found = (current->mob == *(unsigned long long*)key); break;
            case 4: found = (strcmp(current->email, (char*)key) == 0); break;
            case 5: found = (strcmp(current->name, (char*)key) == 0); break;
        }
        if (!found) current = current->next;
    }
    return current;
}

int is_roll_unique(int roll);
int is_prn_unique(int prn);
int is_mobile_unique(unsigned long long mob);
int is_email_unique(const char* email);

int get_validated_int(const char* prompt, int* value, int min, int (*unique_check)(int)) {
    char temp[20];
    int valid = 0;
    
    while (!valid) {
        printf("%s", prompt);
        fgets(temp, sizeof(temp), stdin);
        temp[strcspn(temp, "\n")] = '\0';

        char *endptr;
        long r = strtol(temp, &endptr, 10);
        
        if (*endptr != '\0' || r < min) {
            printf("Invalid input. Must be a number >= %d.\n", min);
        } else if (unique_check && unique_check((int)r)) {
            printf("This value already exists.\n");
        } else {
            *value = (int)r;
            valid = 1;
        }
    }
    return valid;
}

int get_validated_string(const char* prompt, char* buffer, int size, int (*validation_func)(const char*), int (*unique_check)(const char*)) {
    int valid = 0;
    
    while (!valid) {
        printf("%s", prompt);
        fgets(buffer, size, stdin);
        buffer[strcspn(buffer, "\n")] = '\0';

        if (!validation_func(buffer)) {
            printf("Invalid format.\n");
        } else if (unique_check && unique_check(buffer)) {
            printf("This value already exists.\n");
        } else {
            valid = 1;
        }
    }
    return valid;
}

int is_roll_unique(int roll) { 
    return find_student(1, &roll) != NULL; 
}

int is_prn_unique(int prn) { 
    return find_student(2, &prn) != NULL; 
}

int is_mobile_unique(unsigned long long mob) { 
    return find_student(3, &mob) != NULL; 
}

int is_email_unique(const char* email) { 
    return find_student(4, (char*)email) != NULL; 
}


void print_student(const Student *s) {
    printf("\n--- Student Details ---\n");
    printf("Name   : %s\n", s->name);
    printf("Roll No: %d\n", s->roll_no);
    printf("PRN    : %d\n", s->prn);
    printf("Mobile : %llu\n", s->mob);
    printf("Email  : %s\n", s->email);
    printf("----------------------\n");
}

Student* create_student() {
    Student* new_student = (Student*)malloc(sizeof(Student));
    if (new_student != NULL) {
        new_student->next = NULL;
    }
    return new_student;
}

void input_student_data(Student* student) {
    get_validated_string("Enter name: ", student->name, sizeof(student->name), is_all_alpha, NULL);

    get_validated_int("Enter roll number: ", &student->roll_no, 1, is_roll_unique);

    char prn_prompt[] = "Enter PRN (8 digits starting with 1): ";
    int valid_prn = 0;
    while (!valid_prn) {
        char temp[20];
        printf("%s", prn_prompt);
        fgets(temp, sizeof(temp), stdin);
        temp[strcspn(temp, "\n")] = '\0';
        
        if (is_valid_number(temp, 8) && temp[0] == '1') {
            int prn = atoi(temp);
            if (!is_prn_unique(prn)) {
                student->prn = prn;
                valid_prn = 1;
            } else {
                printf("PRN already exists.\n");
            }
        } else {
            printf("Invalid PRN. Must be 8 digits starting with 1.\n");
        }
    }

    char mob_prompt[] = "Enter mobile number (10 digits starting with 6-9): ";
    int valid_mob = 0;
    while (!valid_mob) {
        char temp[20];
        printf("%s", mob_prompt);
        fgets(temp, sizeof(temp), stdin);
        temp[strcspn(temp, "\n")] = '\0';
        
        if (is_valid_number(temp, 10) && (temp[0] >= '6' && temp[0] <= '9')) {
            unsigned long long mob = strtoull(temp, NULL, 10);
            if (!is_mobile_unique(mob)) {
                student->mob = mob;
                valid_mob = 1;
            } else {
                printf("Mobile number already exists.\n");
            }
        } else {
            printf("Invalid mobile number.\n");
        }
    }

    get_validated_string("Enter email: ", student->email, sizeof(student->email), is_valid_email, is_email_unique);
}


void add_student_at_front() {
    Student* new_student = create_student();
    if (new_student == NULL) {
        printf("Memory allocation failed!\n");
        return;
    }

    input_student_data(new_student);
    
    new_student->next = head;
    head = new_student;
    
    printf("Student added at front successfully!\n");
}

void add_student_at_end() {
    Student* new_student = create_student();
    if (new_student == NULL) {
        printf("Memory allocation failed!\n");
        return;
    }

    input_student_data(new_student);

    if (head == NULL) {
        head = new_student;
    } else {
        Student* current = head;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = new_student;
    }
    printf("Student added successfully!\n");
}

void add_student_after_roll() {
    char temp[20];
    int roll_no;
    int valid_input = 0;
    
    while (!valid_input) {
        printf("Enter roll number after which to insert: ");
        fgets(temp, sizeof(temp), stdin);
        temp[strcspn(temp, "\n")] = '\0';

        char *endptr;
        long r = strtol(temp, &endptr, 10);
        
        if (*endptr != '\0' || r <= 0) {
            printf("Invalid input. Please enter a positive integer only.\n");
        } else {
            roll_no = (int)r;
            valid_input = 1;
        }
    }

    Student* target = find_student(1, &roll_no);
    if (target == NULL) {
        printf("Student with roll number %d not found.\n", roll_no);
        return;
    }

    Student* new_student = create_student();
    if (new_student == NULL) {
        printf("Memory allocation failed!\n");
        return;
    }

    input_student_data(new_student);
    new_student->next = target->next;
    target->next = new_student;
    printf("Student inserted successfully!\n");
}

void display_all_students() {
    if (head == NULL) {
        printf("No students found.\n");
        return;
    }

    Student* current = head;
    int count = 1;
    while (current != NULL) {
        printf("\n--- Student %d ---", count++);
        print_student(current);
        current = current->next;
    }
}

void search_students() {
    char temp[20];
    int choice;
    int valid_choice = 0;
    
    while (!valid_choice) {
        printf("\nSearch by:\n");
        printf("1. Name\n2. Roll Number\n3. PRN\n");
        printf("4. Mobile\n5. Email\n6. Back\n");
        printf("Enter choice: ");
        
        fgets(temp, sizeof(temp), stdin);
        temp[strcspn(temp, "\n")] = '\0';
        
        char *endptr;
        long c = strtol(temp, &endptr, 10);
        
        if (*endptr != '\0' || c < 1 || c > 6) {
            printf("Invalid choice. Please enter a number between 1-6.\n");
        } else {
            choice = (int)c;
            valid_choice = 1;
        }
    }

    if (choice == 6) return;

    Student* found = NULL;
    char search_str[50];
    int search_int;
    unsigned long long search_llu;
    int search_success = 0;
    
    if (choice == 1) {
        printf("Enter name to search: ");
        fgets(search_str, sizeof(search_str), stdin);
        search_str[strcspn(search_str, "\n")] = '\0';
        found = find_student(5, search_str);
        search_success = (found != NULL);
    } 
    else if (choice == 2) {
        int valid_roll = 0;
        while (!valid_roll) {
            printf("Enter roll number to search: ");
            fgets(temp, sizeof(temp), stdin);
            temp[strcspn(temp, "\n")] = '\0';
            
            char *endptr;
            long r = strtol(temp, &endptr, 10);
            
            if (*endptr != '\0' || r <= 0) {
                printf("Invalid roll number. Please enter a positive integer.\n");
            } else {
                search_int = (int)r;
                valid_roll = 1;
            }
        }
        found = find_student(1, &search_int);
        search_success = (found != NULL);
    } 
    else if (choice == 3) {
        int valid_prn = 0;
        while (!valid_prn) {
            printf("Enter PRN to search: ");
            fgets(temp, sizeof(temp), stdin);
            temp[strcspn(temp, "\n")] = '\0';
            
            char *endptr;
            long p = strtol(temp, &endptr, 10);
            
            if (*endptr != '\0' || p <= 0) {
                printf("Invalid PRN. Please enter a positive integer.\n");
            } else {
                search_int = (int)p;
                valid_prn = 1;
            }
        }
        found = find_student(2, &search_int);
        search_success = (found != NULL);
    } 
    else if (choice == 4) {
        int valid_mobile = 0;
        while (!valid_mobile) {
            printf("Enter mobile number to search: ");
            fgets(temp, sizeof(temp), stdin);
            temp[strcspn(temp, "\n")] = '\0';
            
            char *endptr;
            unsigned long long m = strtoull(temp, &endptr, 10);
            
            if (*endptr != '\0' || m < 1000000000ULL || m > 9999999999ULL) {
                printf("Invalid mobile number. Please enter a 10-digit number.\n");
            } else {
                search_llu = m;
                valid_mobile = 1;
            }
        }
        found = find_student(3, &search_llu);
        search_success = (found != NULL);
    } 
    else if (choice == 5) {
        printf("Enter email to search: ");
        fgets(search_str, sizeof(search_str), stdin);
        search_str[strcspn(search_str, "\n")] = '\0';
        found = find_student(4, search_str);
        search_success = (found != NULL);
    }

    if (search_success) {
        print_student(found);
    } else {
        printf("Student not found.\n");
    }
}

void update_student_field(Student* student, int field_choice) {
    int update_success = 0;
    
    if (field_choice == 1) {
        update_success = get_validated_string("Enter new name: ", student->name, sizeof(student->name), is_all_alpha, NULL);
    } else if (field_choice == 2) {
        update_success = get_validated_int("Enter new roll number: ", &student->roll_no, 1, is_roll_unique);
    } else if (field_choice == 3) {
       
        char temp[20];
        int valid = 0;
        while (!valid) {
            printf("Enter new PRN (8 digits starting with 1): ");
            fgets(temp, sizeof(temp), stdin);
            temp[strcspn(temp, "\n")] = '\0';
            
            if (is_valid_number(temp, 8) && temp[0] == '1') {
                int prn = atoi(temp);
                Student* existing = find_student(2, &prn);
                if (existing == NULL || existing == student) {
                    student->prn = prn;
                    valid = update_success = 1;
                } else {
                    printf("PRN already exists.\n");
                }
            } else {
                printf("Invalid PRN format.\n");
            }
        }
    } else if (field_choice == 4) {
        char temp[20];
        int valid = 0;
        while (!valid) {
            printf("Enter new mobile number (10 digits starting with 6-9): ");
            fgets(temp, sizeof(temp), stdin);
            temp[strcspn(temp, "\n")] = '\0';
            
            if (is_valid_number(temp, 10) && (temp[0] >= '6' && temp[0] <= '9')) {
                unsigned long long mob = strtoull(temp, NULL, 10);
                Student* existing = find_student(3, &mob);
                if (existing == NULL || existing == student) {
                    student->mob = mob;
                    valid = update_success = 1;
                } else {
                    printf("Mobile number already exists.\n");
                }
            } else {
                printf("Invalid mobile number.\n");
            }
        }
    } else if (field_choice == 5) {
        update_success = get_validated_string("Enter new email: ", student->email, sizeof(student->email), is_valid_email, is_email_unique);
    }

    if (update_success && field_choice != 6) {
        printf("Field updated successfully!\n");
    }
}

void update_student() {
    int roll_no = 0;
    int valid_input = 0;
    char ch;

    printf("Enter roll number of student to update: ");
    while (valid_input == 0) {
        if (scanf("%d", &roll_no) == 1) {
            ch = getchar();
            if (ch == '\n') {
                valid_input = 1;
            } else {
                while (ch != '\n' && ch != EOF) {
                    ch = getchar();
                }
                printf("Invalid input. Please enter digits only: ");
            }
        } else {
            while ((ch = getchar()) != '\n' && ch != EOF);
            printf("Invalid input. Please enter digits only: ");
        }
    }

    Student* student = find_student(1, &roll_no);
    if (student == NULL) {
        printf("Student not found.\n");
        return;
    }

    int choice = 0;
    int updating = 1;

    while (updating == 1) {
        printf("\nUpdate Menu for %s:\n", student->name);
        printf("1. Update Name\n2. Update Roll Number\n3. Update PRN\n");
        printf("4. Update Mobile\n5. Update Email\n6. Update All\n7. Back\n");
        printf("Enter choice: ");

        valid_input = 0;

        while (valid_input == 0) {
            if (scanf("%d", &choice) == 1) {
                ch = getchar();
                if (ch == '\n') {
                    valid_input = 1;
                } else {
                    while (ch != '\n' && ch != EOF) {
                        ch = getchar();
                    }
                    printf("Invalid input. Please enter digits only: ");
                }
            } else {
                while ((ch = getchar()) != '\n' && ch != EOF);
                printf("Invalid input. Please enter digits only: ");
            }
        }

        if (choice >= 1 && choice <= 5) {
            update_student_field(student, choice);
        } else if (choice == 6) {
            input_student_data(student);
            printf("All fields updated successfully!\n");
        } else if (choice == 7) {
            updating = 0;
        } else {
            printf("Invalid choice.\n");
        }
    }
}


void delete_student() {
    int roll_no = 0;
    int valid_input = 0;
    char ch;

    printf("Enter roll number of student to delete: ");
    while (valid_input == 0) {
        if (scanf("%d", &roll_no) == 1) {
            ch = getchar();
            if (ch == '\n') {
                valid_input = 1;
            } else {
                while (ch != '\n' && ch != EOF) {
                    ch = getchar();
                }
                printf("Invalid input. Please enter digits only: ");
            }
        } else {
            while ((ch = getchar()) != '\n' && ch != EOF);
            printf("Invalid input. Please enter digits only: ");
        }
    }

    if (head == NULL) {
        printf("No students found.\n");
        return;
    }

    Student *current = head;
    Student *prev = NULL;
    int found = 0;

    while (current != NULL && found == 0) {
        if (current->roll_no == roll_no) {
            found = 1;
        } else {
            prev = current;
            current = current->next;
        }
    }

    if (found == 0) {
        printf("Student not found.\n");
    } else {
        if (prev == NULL) {
            head = current->next;
        } else {
            prev->next = current->next;
        }
        free(current);
        printf("Student deleted successfully!\n");
    }
}

void free_list() {
    Student* current = head;
    while (current != NULL) {
        Student* temp = current;
        current = current->next;
        free(temp);
    }
    head = NULL;
}

int main() {
    int choice = 0;
    int running = 1;
    int valid_input = 0;
    char ch;

    printf("=== Student Management System ===\n");
    while (running == 1) {
        printf("\n=== MAIN MENU ===\n");
        printf("1. Add Student (at end)\n");
        printf("2. Add Student (at front)\n");
        printf("3. Add Student (after roll)\n");
        printf("4. Display All Students\n");
        printf("5. Search Student\n");
        printf("6. Update Student\n");
        printf("7. Delete Student\n");
        printf("8. Exit\n");

        printf("Enter your choice: ");
        valid_input = 0;

        while (valid_input == 0) {
            if (scanf("%d", &choice) == 1) {
                ch = getchar();
                if (ch == '\n') {
                    valid_input = 1;
                } else {
                    while (ch != '\n' && ch != EOF) {
                        ch = getchar();
                    }
                    printf("Invalid input. Please enter digits only: ");
                }
            } else {
                while ((ch = getchar()) != '\n' && ch != EOF);
                printf("Invalid input. Please enter digits only: ");
            }
        }

        int valid_choice = 1;

        if (choice == 1) {
            add_student_at_end();
        } else if (choice == 2) {
            add_student_at_front();
        } else if (choice == 3) {
            add_student_after_roll();
        } else if (choice == 4) {
            display_all_students();
        } else if (choice == 5) {
            search_students();
        } else if (choice == 6) {
            update_student();
        } else if (choice == 7) {
            delete_student();
        } else if (choice == 8) {
            running = 0;
        } else {
            valid_choice = 0;
        }

        if (valid_choice == 0) {
            printf("Invalid choice. Please enter 1–8.\n");
        }
    }

    printf("Thank you for using the system!\n");
    free_list();
    return 0;
}