#include<stdio.h>

typedef struct address{
    int houseno;
    int block;
    char city[100];
    char state[100];
} add;

void printadd(struct address add);

int main(){
   struct address add[2];
   printf("Enter the address of the first person: \n");
   scanf("%d %d %s %s", &add[0].houseno, &add[0].block, add[0].city, add[0].state);

   printf("Enter the address of the second person: \n");
   scanf("%d %d %s %s", &add[1].houseno, &add[1].block, add[1].city, add[1].state);

   printadd(add[0]);
   printadd(add[1]);
   


    return 0;
}

void printadd(struct address add){
    printf("The address is: %d, %d, %s, %s \n", add.houseno, add.block, add.city, add.state);
}