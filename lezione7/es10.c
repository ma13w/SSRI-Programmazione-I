#include <stdio.h>
#include <limits.h>

#define M 3
#define N 3

struct elem{
    int val, i, j;
};

int main(){
    int matrix[M][N];
    int i, j;
    struct elem max, min;

    max.val = INT_MIN;
    min.val = INT_MAX;

    for (i = 0; i < M; i++){
        for (j = 0; j < N; j++){
            scanf("%d", &matrix[i][j]);
        }
    }

    for (i = 0; i < M; i++){
        for (j = 0; j < N; j++){
            if(matrix[i][j] > max.val){
                max.val = matrix[i][j];
                max.i = i;
                max.j = j;
            }

            if(matrix[i][j] < min.val){
                min.val = matrix[i][j];
                min.i = i;
                min.j = j;
            }
        }
    }


    printf("Massimo: matrix[%d][%d] = %d\n", max.i, max.j, max.val);
    printf("Minimo: matrix[%d][%d] = %d\n", min.i, min.j, min.val);

    return 0;
}