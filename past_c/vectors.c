#include<stdio.h>

typedef struct vectors{
    int x;
    int y;
    int z;
} vec;

int main(){
    vec v1, v2;
    printf("Enter the x, y and z coordinates of the first vector: \n");
    scanf("%d %d %d", &v1.x, &v1.y, &v1.z);

    printf("Enter the x, y and z coordinates of the second vector: \n");
    scanf("%d %d %d", &v2.x, &v2.y, &v2.z);

    printf("The first vector is: %di , %dj , %dk \n", v1.x, v1.y, v1.z);
    printf("The second vector is: %di , %dj , %dk \n", v2.x, v2.y, v2.z);

    printf("The addition of both vectors is: %di , %dj , %dk \n", (v1.x+v2.x), (v1.y+v2.y), (v1.z+v2.z));

    return 0;
}