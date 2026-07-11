#include<stdio.h>

int fib(int n);
int main(){
    int n; 
    printf("Enter the number of terms: ");
    scanf("%d", &n);
    fib(n);
    printf("The %dth term of the fibonacci series is: %d", n, fib(n));
    return 0;
}

int fib(int n){
    if(n==0){
        return 0;
    }
    else if(n==1){
        return 1;
    }
    else{
        for(int i=2; i<=n; i++){
            return fib(n-1) + fib(n-2);
        }
    }
    
    
}