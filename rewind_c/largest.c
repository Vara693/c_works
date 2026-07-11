#include <stdio.h>
int main() {
    int arr[5] = {15, 20, 18, 24, 29};
    int max = arr[0];
    int smax = 0;
    for(int i = 1; i<5; i++){
        if(arr[i] > max){
            max = arr[i];
        }
        
    }

    for(int i = 0; i<5; i++){
        if(arr[i] > smax && arr[i] != max){
            smax = arr[i];
        }
    }
    
    printf("%d", max);
    printf("\n%d", smax);
    return 0;
}