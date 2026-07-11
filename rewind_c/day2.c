#include <stdio.h>
#include <string.h>
#include <stdbool.h>


int isvalidinteger(unsigned int n);
int validlength(unsigned int m);

int main() {
    int num;
    printf("Enter the number of students: \n");
    if(scanf("%d", &num) != 1){
        printf("Value error: Please enter a valid integer and start again.\n");
        while(getchar() != '\n');
        return 0;
    }
    if (num <= 0) {
        printf("Invalid number of students. Exiting....\n");
        return 1;
    }

    char student_name[num][50];
    int roll_no[num], prn[num];
    unsigned long long mob[num];
    char email[num][50];
    int count = 0;
    char start;

    while(1) {
        printf("Enter 'C' to start or 'Q' to quit\n");
        scanf(" %c", &start);

        if (start == 'Q') {
            printf("Thanks\n");
            break;
        }

        if(start == 'C'){
            printf("Enter the student details:\n");

            //Name
            printf("Name: ");
            scanf("%s", student_name[count]);

            //Roll_no
            printf("Roll no: ");
            if(scanf("%d", &roll_no[count]) != 1){
                printf("Value error: Please enter a valid integer.\n");
                while(getchar() != '\n');
                continue;
            }


            int valid = 1;
            for(int i = 0; i < count; i++){
                if(roll_no[i] == roll_no[count]){
                    valid = 0;
                    break;
                }
            }
            if(roll_no[count] <= 0 || roll_no[count] > num){
                valid = 0;
            }
            if(!valid){
                printf("Invalid roll number. Please try again.\n");
                continue; 
            }

            //PRN
            printf("PRN: ");
            if(scanf("%d", &prn[count]) != 1){
                printf("Value error: Please enter a valid integer.\n");
                while(getchar() != '\n');
                continue;
            }

            valid = 1;
            for(int i = 0; i < count; i++){
                if(prn[i] == prn[count]){
                    valid = 0;
                    break;
                }
            }
            if(prn[count] < 10000000){
                printf("Please enter a valid 8 digit prn.\n");
                valid = 0;
                continue;
            }
            if(validlength(prn[count]) != 8){
                valid = 0;
            }
            if(!valid){
                printf("Invalid prn. Please try again.\n");
                continue; 
            }

            //Mob
            printf("Mob: ");
            if(scanf("%llu", &mob[count]) != 1){
                printf("Value error: Please enter a valid integer.\n");
                while(getchar() != '\n');
                continue;
            }

            valid = 1;
            for(int i = 0; i < count; i++){
                if(mob[i] == mob[count]){
                    valid = 0;
                    break;
                }
            }
            if(mob[count] < 6000000000 || mob[count] > 9999999999){
                printf("Please enter a valid 10 digit mobile number starting with 6,7,8,9\n");
                valid = 0;
                continue;
            }
            // if(validlength(mob[count]) != 10){
            //     valid = 0;
            // }
            if(!valid){
                printf("Invalid Mobile number. Please try again.\n");
                continue; 
            }

            //email
            printf("E-mail: ");
            scanf("%s", email[count]);

            valid = 1;
            for(int i = 0; i < count; i++){
                if(strcmp(email[i], email[count]) == 0){
                    valid = 0;
                    break;
                }
            }
            //dots and '@' validation
            int dots = 0;
            int at_count = 0;
            for(int i = 0; email[count][i] != '\0'; i++){
                if(email[count][i] == '.'){
                    dots +=1;
                } 
                if(email[count][i] == '@'){
                    at_count +=1;
                }
            }
            if(dots != 2){
                valid = 0;
            }
            if(at_count != 1){
                valid = 0;
            }
            //@ validation
            // if(strchr(email[count], '@') ==NULL){
            //     valid = 0;
            // }
            
            if(!valid){
                printf("Invalid email. Please try again.\n");
                continue; 
            }
            

            printf("Entry successful \n");
            count++;
            if(count >= num) break;
        } else {
            printf("Please enter a character 'C' or 'Q'.\n");
            continue;
        }
        
    }

    int choice;
    while (1) {
        printf("What you want to search?('6' to quit)\n");
        printf("1. Search by name\n");
        printf("2. Search by Roll no\n");
        printf("3. Search by PRN\n");
        printf("4. Search by mobile no\n");
        printf("5. Search by email\n"); 
        printf("6. Quit\n");
        printf("Enter your choice: \n");
        scanf("%d", &choice);

        int found = 0;
        if (choice == 1) {
            char Name[50];
            // bool completed = true;
            printf("Enter the name: ");
            scanf("%s", Name);
            for (int i = 0; i < count; i++) {
                if (strcmp(student_name[i], Name) == 0) {
                    printf("Name: %s\n", student_name[i]);
                    printf("Roll no: %d\n", roll_no[i]);
                    printf("PRN: %d\n", prn[i]);
                    printf("Mobile: %llu\n", mob[i]);
                    printf("Email: %s\n", email[i]);
                    found = 1;
                }
            }
            if(!found){
                printf("No such name was found.");
            }

        } else if (choice == 2) {
            int Roll;
            printf("Enter the roll: ");
            if(scanf("%d", &Roll) != 1){
                printf("Value error: Please enter a valid integer.\n");
                while(getchar() != '\n');
                continue;
            }
            for (int i = 0; i < count; i++) {
                if (roll_no[i] == Roll) {
                    printf("Name: %s\n", student_name[i]);
                    printf("Roll no: %d\n", roll_no[i]);
                    printf("PRN: %d\n", prn[i]);
                    printf("Mobile: %llu\n", mob[i]);
                    printf("Email: %s\n", email[i]);
                    found = 1;
                }
            }
            if(!found){
                printf("No such roll number was found.");
            }

        } else if (choice == 3) {
            int PRN;
            printf("Enter the PRN: ");
            if(scanf("%d", &PRN) != 1){
                printf("Value error: Please enter a valid integer.\n");
                while(getchar() != '\n');
                continue;
            }
            for (int i = 0; i < count; i++) {
                if (prn[i] == PRN) {
                    printf("Name: %s\n", student_name[i]);
                    printf("Roll no: %d\n", roll_no[i]);
                    printf("PRN: %d\n", prn[i]);
                    printf("Mobile: %llu\n", mob[i]);
                    printf("Email: %s\n", email[i]);
                    found = 1;
                }
            }
            if(!found){
                printf("No such PRN was found.");
            }

        } else if (choice == 4) {
            unsigned long long Mob;
            printf("Enter the Mobile: ");
            if(scanf("%llu", &Mob) != 1){
                printf("Value error: Please enter a valid integer.\n");
                while(getchar() != '\n');
                continue;
            }
            for (int i = 0; i < count; i++) {
                if (mob[i] == Mob) {
                    printf("Name: %s\n", student_name[i]);
                    printf("Roll no: %d\n", roll_no[i]);
                    printf("PRN: %d\n", prn[i]);
                    printf("Mobile: %llu\n", mob[i]);
                    printf("Email: %s\n", email[i]);
                    found = 1;
                }
            }
            if(!found){
                printf("No such mobile number was found.");
            }

        } else if(choice == 5){
            char Email[50];
            printf("Enter the Email: ");
            scanf("%s", Email);
            for (int i = 0; i < count; i++) {
                if (strcmp(email[i], Email) == 0) {
                    printf("Name: %s\n", student_name[i]);
                    printf("Roll no: %d\n", roll_no[i]);
                    printf("PRN: %d\n", prn[i]);
                    printf("Mobile: %llu\n", mob[i]);
                    printf("Email: %s\n", email[i]);
                    found = 1;
                }
            }
            if(!found){
                printf("No such email was found.");
            }

        
        } else if (choice == 6) {
            printf("Thanks\n");
            return 0;
        } else {
            printf("Invalid Input!!!\n");
        }
    }

    return 0;
}

int validlength(unsigned int m){
    if(m == 0){
        return 1;
    }
    int length = 0;
    while(m != 0){
        m = m/10;
        length ++;
    }
    return length;
}

