# include<stdio.h>
#include<math.h>
int main()
{ 
//    int a,b;
//    printf("enter a: ");
//    scanf("%d", &a);

//    printf("enter b: ");
//    scanf("%d", &b);

//    int sum = a+b;

//    printf("Sum of the two no. is %d", sum);
      
    // float radius;
    // float n=2;
    // float pi= pow(radius,n);
    
    // printf("radius of the circle: ");
    // scanf("%f", &radius);
    // printf("Area of the circle: %f", 3.142* pow(radius,n) );






    //  float radius;
    //  printf("enter radius:");
    //  scanf("%f", &radius);
    //  printf("area of the circle is %f", 3.142*pow(radius,2));
        // printf("%d", 5*2-2*3);

        // int a=5.0;
        // a+=5.0;
        // printf("%f",a);

// int a; 
// printf("Enter a number: ");
// scanf("%d", &a);
// printf("%d", a % 2== 0);


// int a;
// printf("Enter number: ");
// scanf("%d", &a);
// printf("%d", (a>9)&&(a<100));

// int a;
// printf("enter 1st no.: ");
// scanf("%d", &a);
// int b;
//  printf("enter 2nd no.:");
//  scanf("%d", &b);
//  if(a>b){
//   printf("b is the smaller number");
//  }
// else{
//   printf("a is the smaller number");
// }


// int a; 
// printf(" enter your age: ");
// scanf("%d", &a);
// if(a>=18){
//   printf("adult \n");
// }
// else if(a>13 && a<18){
//   printf("teen");
// }
// else{
// printf("kid");
// }


// float marks;
// printf("enter your marks: ");
// scanf("%f", &marks);
// if(marks>30 && marks<=100){
//   printf("passed \n");
// } else{
//   printf("failed\n");
// }



// char boom;
// printf("enter your character: ");
// scanf("%c", &boom);
// if(boom>= 'A' && boom<= 'Z'){
//   printf("entered character is uppercase");

// } else if(boom>= 'a' && boom<= 'z'){
//   printf("entered character is lowercase");
// }

// for( int i =0; i <= 10; i= i+1){
//   printf("%d \n", i);
// }

// int a;
// unsigned long long fac = 1;
// printf("Enter your number: ");
// scanf("%d", &a);

// if(a<0){
//   printf("Not a valid input.");
// } else{
//   for(int i=1; i<=a; ++i){
//     fac *= i;
//   }
//   printf("Factorial of %d = %llu\n", a,fac);
// }


// int num;
// int endnum;
// printf("Enter your number: ");
// scanf("%d", &num);
// printf("Enter your end number: ");
// scanf("%d", &endnum);


// for( int i =  num; i<= endnum; i++){
//   printf("%d \n", i);
// }


// int n;
// int sum = 0;

// printf("Enter your number: ");
// scanf("%d", &n);

// for(int i=1;i<=n;i++){
//     sum = sum+i;
// }

// printf("Your sum is: %d",sum);

// int n;

// printf("Enter your number: ");
// scanf("%d", &n);

// for(int i = 1;i<=10;i++){
//     printf("%d \n" , n*i);
// }

// int n;

// for(int i=0;i<=50;i++){
//    printf("Enter your number: ");
//    scanf("%d", &n);

//     if(n % 7 == 0){
//         break;
//     }
    
// }

// printf("not a valid input");

// int n;

// for(int i=5;i<=50;i++){
    
//      if(i%2 == 0){
//         continue;


//      }
//      printf("%d \n",i);

// int num,a;
// a=1;
// printf("enter your number: ");
// scanf("%d", &num);

// for(int i=10;i>=1;i--){
//     printf("%d \n", num*i);
// }

// int sum=0;
// for(int i=5;i<=50;i++){
//      sum=sum+i;
// }

// printf("the sum is: %d", sum);


    
        int arr[100], size, i; //setting array limit and other variables
        printf("Enter size of array: \n");
        scanf("%d",&size);

        printf("Enter the elements in array: \n");
        for(i=0; i<size; i++) // inputting the elements for array
            scanf("%d",&arr[i]);
        int large=arr[0];
        for(i=1; i<size; i++)
            if(arr[i]>large) // checking every element for largest
            large=arr[i];
            printf("The largest element of array is: %d\n",large);

   








   return 0;




}
