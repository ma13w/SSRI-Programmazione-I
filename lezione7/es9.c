#include <stdio.h>

#define M 3
#define N 3

int main(){
    int matrix[M][N];
    int i, j;
    int sum = 0;

    for (i = 0; i < M; i++){
        for (j = 0; j < N; j++){
            scanf("%d", &matrix[i][j]);
        }
    }

    for(i = 0; i < N*M; i+=(N+1)){
        sum += matrix[0][i];
    }

    // for(i = 0; i < N*M; i++){
    //     if(i%(N+1)) sum += matrix[0][i];
    // }

    printf("Somma: %d\n", sum);

    return 0;
}