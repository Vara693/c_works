#include <stdio.h>
#include <string.h>
#include <stdlib.h>
struct student{
    char name[50];
    int roll_no, prn, mob;
};

int main() {
    struct student *s1;
    int num;
    int add;
    printf("Enter  number of students: ");
    scanf("%d", &num);
    s1 = (struct student*)calloc(num,sizeof(struct student));

    for(int i=0;i<num;i++){
        char coke;
        printf("Enter 'C' to start or 'Q' to quit\n");
        scanf(" %c", &coke);
        if (coke == 'C') {
            printf("Enter student %d's details:\n", i+1);

            printf("Name: ");
            scanf("%s", &s1[i].name);

            printf("Roll no: ");
            scanf("%d", &s1[i].roll_no);

            printf("PRN: ");
            scanf("%d", &s1[i].prn);

            printf("Mob: ");
            scanf("%d", &s1[i].mob);  
            
        }
        else if (coke == 'Q') {
            printf("Thanks");
            break;
        }
    }
    return 0;
}