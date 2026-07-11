#include <stdio.h>
#include <string.h>
#include <ctype.h>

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

int main(){
    int num, count = 0;
    char choice;
    Student students[max_stu];

    printf("Enter the number of students (<= %d): ", max_stu);
    if(scanf("%d", &num) != 1 || num <= 0 || num > max_stu){
        printf("Invalid input. Please restart and enter a valid integer within limit.\n");
        return 1;
    }

    int end_input = 0;
    while(!end_input){
        printf("Enter 'C' to continue or 'Q' to quit: ");
        scanf(" %c", &choice);

        if(choice == 'Q') {
            printf("Thanks!\n");
            end_input = 1;
        } else if(choice != 'C') {
            printf("Invalid choice. Enter 'C' or 'Q'.\n");
        } else{
            if(count >= num) {
                printf("Maximum number of students reached.\n");
                end_input = 1;
            } else {
                Student *s = &students[count];
                int valid = 1;

                // name
                printf("Name: ");
                scanf("%s", (*s).name);
                for (int i = 0; (*s).name[i] != '\0'; i++) {
                    if (!isalpha((*s).name[i])) {
                        valid = 0;
                    }
                }
                if(!valid) {
                    printf("Use only alphabets.\n");
                }


                // roll no
                if(valid){
                    printf("Roll No: ");
                    if(scanf("%d", &(*s).roll_no) != 1 || (*s).roll_no <= 0){
                        printf("Invalid roll number.\n");
                        while (getchar() != '\n');
                        valid = 0;
                    }
                }
                for(int i = 0; i < count && valid; i++){
                    if(students[i].roll_no == (*s).roll_no){
                        printf("Roll number already exists.\n");
                        valid = 0;
                    }
                }

                // prn
                if(valid){
                    printf("PRN (8 digits): ");
                    if(scanf("%d", &(*s).prn) != 1 || valid_length((*s).prn) != 8) {
                        printf("Invalid PRN.\n");
                        while (getchar() != '\n');
                        valid = 0;
                    }
                }
                for(int i = 0; i < count && valid; i++){
                    if (students[i].prn == (*s).prn){
                        printf("PRN already exists.\n");
                        valid = 0;
                    }
                }

                // mobile
                if(valid) {
                    printf("Mobile (10-digit, starts with 6-9): ");
                    if(scanf("%llu", &(*s).mob) != 1 || (*s).mob < 6000000000 || (*s).mob > 9999999999) {
                        printf("Invalid mobile number.\n");
                        while (getchar() != '\n');
                        valid = 0;
                    }
                }
                for (int i = 0; i < count && valid; i++){
                    if(students[i].mob == (*s).mob){
                        printf("Mobile number already exists.\n");
                        valid = 0;
                    }
                }

                // email
                if(valid) {
                    printf("Email: ");
                    scanf("%s", (*s).email);
                    int dots = 0, ats = 0;
                    if(!(islower((*s).email[0]))){
                        printf("Enter a valid email");
                        valid = 0;
                    }
                    for(int i = 0; (*s).email[i] != '\0' && valid; i++){
                        if ((*s).email[i] == '.'){
                            dots++;
                        } else if ((*s).email[i] == '@'){
                            ats++;
                        } else if (!islower((*s).email[i])){
                            printf("Invalid character has entered \n");
                            valid = 0;
                        }
                    }
                    if(dots < 1 || ats != 1 && valid) {
                        printf("Invalid email format.\n");
                        valid = 0;
                    }
                }
                for(int i = 0; i < count && valid; i++){
                    if(strcmp(students[i].email, (*s).email) == 0) {
                        printf("Email already exists.\n");
                        valid = 0;
                    }
                }

                if(valid) {
                    printf("Entry successful!\n");
                    count++;
                }
            }
        }
    }

    // search
    int exit_search = 0;
    while(!exit_search){
        int search_choice;
        printf("\nSearch menu (6 to quit):\n");
        printf("1. By Name\n2. By Roll No\n3. By PRN\n4. By Mobile\n5. By Email\n6. Quit\nChoice: ");
        if(scanf("%d", &search_choice) != 1){
            printf("Invalid input.\n");
            while(getchar() != '\n');
        } else{

            int found = 0;
            if(search_choice == 1) {
                char name[50];
                printf("Enter name: ");
                scanf("%s", name);
                for(int i = 0; i < count; i++){
                    if(strcmp(students[i].name, name) == 0) {
                        print_student(&students[i]);
                        found = 1;
                    }
                }
            } else if(search_choice == 2) {
                int roll;
                printf("Enter roll no: ");
                if (scanf("%d", &roll) != 1){
                    printf("Invalid input.\n");
                    while(getchar() != '\n');
                } else{
                    for (int i = 0; i < count; i++) {
                        if (students[i].roll_no == roll) {
                            print_student(&students[i]);
                            found = 1;
                        }
                    }
                }
            } else if(search_choice == 3) {
                int p;
                printf("Enter PRN: ");
                if(scanf("%d", &p) != 1) {
                    printf("Invalid input.\n");
                    while(getchar() != '\n');
                } else{
                    for(int i = 0; i < count; i++){
                        if(students[i].prn == p) {
                            print_student(&students[i]);
                            found = 1;
                        }
                    }
                }
            } else if(search_choice == 4) {
                unsigned long long m;
                printf("Enter Mobile No: ");
                if(scanf("%llu", &m) != 1) {
                    printf("Invalid input.\n");
                    while(getchar() != '\n');
                } else{
                    for (int i = 0; i < count; i++) {
                        if (students[i].mob == m) {
                            print_student(&students[i]);
                            found = 1;
                        }
                    }
                }
            } else if(search_choice == 5) {
                char mail[50];
                printf("Enter Email: ");
                scanf("%s", mail);
                for(int i = 0; i < count; i++){
                    if(strcmp(students[i].email, mail) == 0) {
                        print_student(&students[i]);
                        found = 1;
                    }
                }
            } else if(search_choice == 6) {
                printf("Thanks!\n");
                exit_search = 1;
            } else{
                printf("Invalid option. Try again.\n");
            }

            if(!found && search_choice >= 1 && search_choice <= 5){
                printf("No record found.\n");
            }

        }
    }

    return 0;
}

int valid_length(unsigned long long n){
    int len = 0;
    while(n > 0){
        n /= 10;
        len++;
    }
    return len;
}

void print_student(const Student *s){
    printf("Name   : %s\n", (*s).name);
    printf("Roll No: %d\n", (*s).roll_no);
    printf("PRN    : %d\n", (*s).prn);
    printf("Mobile : %llu\n", (*s).mob);
    printf("Email  : %s\n", (*s).email);
}
