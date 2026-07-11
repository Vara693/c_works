// #include <stdio.h>
// int fac(int n);
// int main() {
//     int num;
//     scanf("%d", &num);
//     printf("%d", fac(num));
//     return 0;
// }

// int fac(int n){
//     if(n==0 || n==1){
//         return 1;
//     }
//     else{
//         return n*fac(n-1);
//     }
// }


// #include <stdio.h>

// int main() {
//     int i;
//     int should_exit_loop = 0; // Flag variable

//     for (i = 0; i < 10 && !should_exit_loop; i++) {
//         if (i == 5) {
//             should_exit_loop = 1; // Set the flag to exit
//         }
//         if (!should_exit_loop) { // Only print if we haven't decided to exit
//             printf("%d ", i);
//         }
//     }
//     printf("\nLoop finished.\n");
//     return 0;
// }


//Uninitialized variables are dangerous
// #include <stdio.h>
// int main() {
//     // int x;
//     // printf("%d", x);
//     int a = 5, b = 2;
//     float result = a / b; // result is 2.0, not 2.5
//     printf("%f \n", result);
//     float alpah = (float)a/b;
//     printf("%f", alpah);

//     return 0;
// }


// #include <stdio.h>

// int main() {
//     char *p = "Hello";
//     p[0] = 'h'; // likely crash
//     printf("%s\n", p);
//     return 0;
// }


#include <stdio.h>

int main() {
    char arr[] = "Hello";
    arr[0] = 'h'; // works fine
    printf("%s\n", arr);
    return 0;
}