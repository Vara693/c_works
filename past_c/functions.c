# include<stdio.h>
# include<math.h>
void front(float n);

int main() {
    float n;
    printf("Enter your number: ");
    scanf("%f", &n);
front(n);

    return 0;
}


void front(float n){
    float sq= pow(n,2);
    printf("The square of %f is ", sq);
}
    

