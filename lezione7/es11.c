#include <stdio.h>

#define M 3
#define N 3

int main(){
    int matrix[M][N];
    int i, j, flag = 1;

    for (i = 0; i < M; i++){
        for (j = 0; j < N; j++){
            scanf("%d", &matrix[i][j]);
        }
    }

    for (i = 0; i < M; i++){
        for (j = 0; j < N; j++){
            if(matrix[i][j] != matrix[j][i]) flag = 0;
        }
    }

    if(flag) printf("Simmetrica!\n");
    else printf("Non simmetrica!\n");

    return 0;
}