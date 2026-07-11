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

// Validation functions
int is_all_alpha(const char *s) {
    int i = 0;
    while (s[i] != '\0') {
        if (!isalpha(s[i]) && s[i] != ' ') {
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

#include <stdio.h>
#include <string.h>
#include <ctype.h>

int is_valid_email(const char *email) {
    if (!email || !*email) return 0;

    int len = strlen(email);
    if (len < 9) return 0; 

    int at_count = 0;
    int at_pos = -1;

    for (int i = 0; i < len; i++) {
        if (email[i] == '@') {
            at_count++;
            at_pos = i;
        }
    }


    if (at_count != 1 || at_pos == 0 || at_pos == len - 1) {
        return 0;
    }

    for (int i = 0; i < at_pos; i++) {
        char c = email[i];
        if (!(isalnum(c) || c == '.' || c == '_')) {
            return 0;  
        }
        if (i > 0 && (c == '.' || c == '_') &&
            (email[i - 1] == '.' || email[i - 1] == '_')) {
            return 0;  
        }
    }
    if (!isalnum(email[0]) || !isalnum(email[at_pos - 1])) {
        return 0;  
    }

    // Domain part (after @)
    const char *domain = email + at_pos + 1;
    int domain_len = strlen(domain);


    char *dot = strrchr(domain, '.');
    if (!dot || dot == domain || dot == domain + domain_len - 1) {
        return 0;
    }

    for (int i = 0; i < domain_len; i++) {
        char c = domain[i];
        if (!(isalnum(c) || c == '.')) {
            return 0;  
        }
        if (i > 0 && (c == '.') && (domain[i - 1] == '.')) {
            return 0;  
        }
    }

    const char *tld = dot + 1;
    if (strlen(tld) < 2) return 0;
    for (int i = 0; tld[i]; i++) {
        if (!isalpha(tld[i])) return 0;
    }

    return 1;
}


// Utility functions
void print_student(const Student *s) {
    printf("\n--- Student Details ---\n");
    printf("Name   : %s\n", s->name);
    printf("Roll No: %d\n", s->roll_no);
    printf("PRN    : %d\n", s->prn);
    printf("Mobile : %llu\n", s->mob);
    printf("Email  : %s\n", s->email);
    printf("----------------------\n");
}

// Check if roll number exists
Student* find_student_by_roll(int roll_no) {
    Student* current = head;
    while (current != NULL) {
        if (current->roll_no == roll_no) {
            return current;
        }
        current = current->next;
    }
    return NULL;
}

// Check if PRN exists
Student* find_student_by_prn(int prn) {
    Student* current = head;
    while (current != NULL) {
        if (current->prn == prn) {
            return current;
        }
        current = current->next;
    }
    return NULL;
}

// Check if mobile exists
Student* find_student_by_mobile(unsigned long long mob) {
    Student* current = head;
    while (current != NULL) {
        if (current->mob == mob) {
            return current;
        }
        current = current->next;
    }
    return NULL;
}

// Check if email exists
Student* find_student_by_email(const char* email) {
    Student* current = head;
    while (current != NULL) {
        if (strcmp(current->email, email) == 0) {
            return current;
        }
        current = current->next;
    }
    return NULL;
}

// Create a new student node
Student* create_student() {
    Student* new_student = (Student*)malloc(sizeof(Student));
    if (new_student == NULL) {
        printf("Memory allocation failed!\n");
        return NULL;
    }
    new_student->next = NULL;
    return new_student;
}

// Input student data with validation
void input_student_data(Student* student) {
    // Input name
    int valid = 0;
    while (valid == 0) {
        printf("Enter name: ");
        fgets(student->name, sizeof(student->name), stdin);
        student->name[strcspn(student->name, "\n")] = '\0';
        if (is_all_alpha(student->name)) {
            valid = 1;
        } else {
            printf("Use only alphabets and spaces.\n");
        }
    }

    // Input roll number
    valid = 0;
    while (valid == 0) {
        char temp[20];
        printf("Enter roll number: ");
        fgets(temp, sizeof(temp), stdin);
        temp[strcspn(temp, "\n")] = '\0';

        char *endptr;
        long r = strtol(temp, &endptr, 10);
        if (*endptr != '\0' || r <= 0) {
            printf("Invalid roll number.\n");
        } else {
            if (find_student_by_roll((int)r) != NULL) {
                printf("Roll number already exists.\n");
            } else {
                student->roll_no = (int)r;
                valid = 1;
            }
        }
    }

    // Input PRN
    valid = 0;
    while (valid == 0) {
        char temp[20];
        printf("Enter PRN (8 digits starting with 1): ");
        fgets(temp, sizeof(temp), stdin);
        temp[strcspn(temp, "\n")] = '\0';
        if (is_valid_number(temp, 8) && temp[0] == '1') {
            int prn = atoi(temp);
            if (find_student_by_prn(prn) != NULL) {
                printf("PRN already exists.\n");
            } else {
                student->prn = prn;
                valid = 1;
            }
        } else {
            printf("Invalid PRN. Must be 8 digits starting with 1.\n");
        }
    }

    // Input mobile
    valid = 0;
    while (valid == 0) {
        char temp[20];
        printf("Enter mobile number (10 digits starting with 6-9): ");
        fgets(temp, sizeof(temp), stdin);
        temp[strcspn(temp, "\n")] = '\0';
        if (is_valid_number(temp, 10) && (temp[0] >= '6' && temp[0] <= '9')) {
            unsigned long long mob = strtoull(temp, NULL, 10);
            if (find_student_by_mobile(mob) != NULL) {
                printf("Mobile number already exists.\n");
            } else {
                student->mob = mob;
                valid = 1;
            }
        } else {
            printf("Invalid mobile number.\n");
        }
    }

    // Input email
    valid = 0;
    while (valid == 0) {
        printf("Enter email: ");
        fgets(student->email, sizeof(student->email), stdin);
        student->email[strcspn(student->email, "\n")] = '\0';
        if (is_valid_email(student->email)) {
            if (find_student_by_email(student->email) != NULL) {
                printf("Email already exists.\n");
            } else {
                valid = 1;
            }
        } else {
            printf("Invalid email format.\n");
        }
    }
}

// CREATE - Add student at the end
void add_student_at_end() {
    Student* new_student = create_student();
    if (new_student == NULL) return;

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

// CREATE - Add student after a specific roll number
void add_student_after_roll() {
    int roll_no;
    printf("Enter roll number after which to insert: ");
    if (scanf("%d", &roll_no) != 1) {
        printf("Invalid input.\n");
        while (getchar() != '\n');
        return;
    }
    while (getchar() != '\n');

    Student* target = find_student_by_roll(roll_no);
    if (target == NULL) {
        printf("Student with roll number %d not found.\n", roll_no);
        return;
    }

    Student* new_student = create_student();
    if (new_student == NULL) return;

    input_student_data(new_student);

    new_student->next = target->next;
    target->next = new_student;
    printf("Student inserted successfully after roll number %d!\n", roll_no);
}

// READ - Display all students
void display_all_students() {
    if (head == NULL) {
        printf("No students found.\n");
        return;
    }

    Student* current = head;
    int count = 1;
    while (current != NULL) {
        printf("\n--- Student %d ---", count);
        print_student(current);
        current = current->next;
        count++;
    }
}

// READ - Search students
void search_students() {
    int choice;
    printf("\nSearch by:\n");
    printf("1. Name\n");
    printf("2. Roll Number\n");
    printf("3. PRN\n");
    printf("4. Mobile\n");
    printf("5. Email\n");
    printf("6. Back to main menu\n");
    printf("Enter choice: ");
    
    if (scanf("%d", &choice) != 1) {
        printf("Invalid input.\n");
        while (getchar() != '\n');
        return;
    }
    while (getchar() != '\n');

    Student* found = NULL;
    char search_str[50];
    int search_int;
    unsigned long long search_llu;

    switch (choice) {
        case 1:
            printf("Enter name to search: ");
            fgets(search_str, sizeof(search_str), stdin);
            search_str[strcspn(search_str, "\n")] = '\0';
            found = head;
            while (found != NULL) {
                if (strcmp(found->name, search_str) == 0) {
                    print_student(found);
                    return;
                }
                found = found->next;
            }
            break;

        case 2:
            printf("Enter roll number to search: ");
            if (scanf("%d", &search_int) == 1) {
                found = find_student_by_roll(search_int);
                if (found != NULL) {
                    print_student(found);
                } else {
                    printf("Student not found.\n");
                }
            } else {
                printf("Invalid input.\n");
            }
            while (getchar() != '\n');
            break;

        case 3:
            printf("Enter PRN to search: ");
            if (scanf("%d", &search_int) == 1) {
                found = find_student_by_prn(search_int);
                if (found != NULL) {
                    print_student(found);
                } else {
                    printf("Student not found.\n");
                }
            } else {
                printf("Invalid input.\n");
            }
            while (getchar() != '\n');
            break;

        case 4:
            printf("Enter mobile number to search: ");
            if (scanf("%llu", &search_llu) == 1) {
                found = find_student_by_mobile(search_llu);
                if (found != NULL) {
                    print_student(found);
                } else {
                    printf("Student not found.\n");
                }
            } else {
                printf("Invalid input.\n");
            }
            while (getchar() != '\n');
            break;

        case 5:
            printf("Enter email to search: ");
            fgets(search_str, sizeof(search_str), stdin);
            search_str[strcspn(search_str, "\n")] = '\0';
            found = find_student_by_email(search_str);
            if (found != NULL) {
                print_student(found);
            } else {
                printf("Student not found.\n");
            }
            break;

        case 6:
            return;

        default:
            printf("Invalid choice.\n");
            return;
    }

    if (choice == 1 && found == NULL) {
        printf("Student not found.\n");
    }
}

// UPDATE - Update student information
void update_student() {
    int roll_no;
    printf("Enter roll number of student to update: ");
    if (scanf("%d", &roll_no) != 1) {
        printf("Invalid input.\n");
        while (getchar() != '\n');
        return;
    }
    while (getchar() != '\n');

    Student* student = find_student_by_roll(roll_no);
    if (student == NULL) {
        printf("Student not found.\n");
        return;
    }

    int choice;
    do {
        printf("\nUpdate Menu for %s:\n", student->name);
        printf("1. Update Name\n");
        printf("2. Update Roll Number\n");
        printf("3. Update PRN\n");
        printf("4. Update Mobile\n");
        printf("5. Update Email\n");
        printf("6. Update All\n");
        printf("7. Back to main menu\n");
        printf("Enter choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input.\n");
            while (getchar() != '\n');
            continue;
        }
        while (getchar() != '\n');

        switch (choice) {
            case 1: {
                int valid = 0;
                while (valid == 0) {
                    printf("Enter new name: ");
                    fgets(student->name, sizeof(student->name), stdin);
                    student->name[strcspn(student->name, "\n")] = '\0';
                    if (is_all_alpha(student->name)) {
                        valid = 1;
                        printf("Name updated successfully!\n");
                    } else {
                        printf("Use only alphabets and spaces.\n");
                    }
                }
                break;
            }

            case 2: {
                int valid = 0;
                while (valid == 0) {
                    char temp[20];
                    printf("Enter new roll number: ");
                    fgets(temp, sizeof(temp), stdin);
                    temp[strcspn(temp, "\n")] = '\0';

                    char *endptr;
                    long r = strtol(temp, &endptr, 10);
                    if (*endptr != '\0' || r <= 0) {
                        printf("Invalid roll number.\n");
                    } else {
                        Student* existing = find_student_by_roll((int)r);
                        if (existing != NULL && existing != student) {
                            printf("Roll number already exists.\n");
                        } else {
                            student->roll_no = (int)r;
                            valid = 1;
                            printf("Roll number updated successfully!\n");
                        }
                    }
                }
                break;
            }

            case 3: {
                int valid = 0;
                while (valid == 0) {
                    char temp[20];
                    printf("Enter new PRN (8 digits starting with 1): ");
                    fgets(temp, sizeof(temp), stdin);
                    temp[strcspn(temp, "\n")] = '\0';
                    if (is_valid_number(temp, 8) && temp[0] == '1') {
                        int prn = atoi(temp);
                        Student* existing = find_student_by_prn(prn);
                        if (existing != NULL && existing != student) {
                            printf("PRN already exists.\n");
                        } else {
                            student->prn = prn;
                            valid = 1;
                            printf("PRN updated successfully!\n");
                        }
                    } else {
                        printf("Invalid PRN. Must be 8 digits starting with 1.\n");
                    }
                }
                break;
            }

            case 4: {
                int valid = 0;
                while (valid == 0) {
                    char temp[20];
                    printf("Enter new mobile number (10 digits starting with 6-9): ");
                    fgets(temp, sizeof(temp), stdin);
                    temp[strcspn(temp, "\n")] = '\0';
                    if (is_valid_number(temp, 10) && (temp[0] >= '6' && temp[0] <= '9')) {
                        unsigned long long mob = strtoull(temp, NULL, 10);
                        Student* existing = find_student_by_mobile(mob);
                        if (existing != NULL && existing != student) {
                            printf("Mobile number already exists.\n");
                        } else {
                            student->mob = mob;
                            valid = 1;
                            printf("Mobile number updated successfully!\n");
                        }
                    } else {
                        printf("Invalid mobile number.\n");
                    }
                }
                break;
            }

            case 5: {
                int valid = 0;
                while (valid == 0) {
                    printf("Enter new email: ");
                    fgets(student->email, sizeof(student->email), stdin);
                    student->email[strcspn(student->email, "\n")] = '\0';
                    if (is_valid_email(student->email)) {
                        Student* existing = find_student_by_email(student->email);
                        if (existing != NULL && existing != student) {
                            printf("Email already exists.\n");
                        } else {
                            valid = 1;
                            printf("Email updated successfully!\n");
                        }
                    } else {
                        printf("Invalid email format.\n");
                    }
                }
                break;
            }

            case 6: {
                printf("Updating all fields...\n");
                input_student_data(student);
                printf("All fields updated successfully!\n");
                break;
            }

            case 7:
                return;

            default:
                printf("Invalid choice.\n");
                break;
        }
    } while (choice != 7);
}

// DELETE - Delete student
void delete_student() {
    int roll_no;
    printf("Enter roll number of student to delete: ");
    if (scanf("%d", &roll_no) != 1) {
        printf("Invalid input.\n");
        while (getchar() != '\n');
        return;
    }
    while (getchar() != '\n');

    if (head == NULL) {
        printf("No students found.\n");
        return;
    }

    // If head is the student to delete
    if (head->roll_no == roll_no) {
        Student* temp = head;
        head = head->next;
        free(temp);
        printf("Student deleted successfully!\n");
        return;
    }

    // Find the student to delete
    Student* current = head;
    while (current->next != NULL && current->next->roll_no != roll_no) {
        current = current->next;
    }

    if (current->next == NULL) {
        printf("Student not found.\n");
    } else {
        Student* temp = current->next;
        current->next = current->next->next;
        free(temp);
        printf("Student deleted successfully!\n");
    }
}

// Free all memory
void free_list() {
    Student* current = head;
    while (current != NULL) {
        Student* temp = current;
        current = current->next;
        free(temp);
    }
    head = NULL;
}

// Main function
int main() {
    int choice;
    printf("=== Student Management System (Linked List) ===\n");
    printf("Welcome to the Student Management System!\n");

    do {
        printf("\n=== MAIN MENU ===\n");
        printf("1. Add Student (at end)\n");
        printf("2. Add Student (after specific roll number)\n");
        printf("3. Display All Students\n");
        printf("4. Search Student\n");
        printf("5. Update Student\n");
        printf("6. Delete Student\n");
        printf("7. Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Please enter a number.\n");
            while (getchar() != '\n');
            continue;
        }
        while (getchar() != '\n');

        switch (choice) {
            case 1:
                add_student_at_end();
                break;

            case 2:
                add_student_after_roll();
                break;

            case 3:
                display_all_students();
                break;

            case 4:
                search_students();
                break;

            case 5:
                update_student();
                break;

            case 6:
                delete_student();
                break;

            case 7:
                printf("Thank you for using the Student Management System!\n");
                free_list();
                return 0;

            default:
                printf("Invalid choice. Please enter a number between 1-7.\n");
                break;
        }
    } while (choice != 7);

    return 0;
}
