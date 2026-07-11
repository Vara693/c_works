#include <stdio.h>
#include <stdlib.h> 
#include <time.h>   

int main() {
    srand(time(NULL));

    int nums[1000];
    int sum = 0;
    int start_index = 0;

    for (int i = 0; i < 1000; i++) {
        int value = (rand() % 1000) + 1;
        nums[i] = value;
    }

    for (int j = 0; j < 10; j++) {
        sum += nums[j];
    }
    printf("Initial sum: %d\n", sum);

    int max_sum = sum; 
    for (int k = 10; k < 1000; k++) {
        sum = nums[k] + sum - nums[k - 10]; 
        if (max_sum < sum) {
            max_sum = sum;
            start_index = k - 9; 
        }
    }

    printf("Maximum sum: %d\n", max_sum);
    printf("Index range: (%d, %d)\n", start_index, start_index + 9);

    printf("Range: ");
    for (int i = 0; i < 10; i++) {
        printf("%d ", nums[start_index + i]);
    }

    return 0;
}