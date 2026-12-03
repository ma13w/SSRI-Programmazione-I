#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 10

void stampa(int m[][N]);
void inizializza(int m[][N]);
int vicini(int m[][N], int row, int col);
void nuovaGenerazione(int m[][N], int newM[][N]);
void copyMatrix(int src[][N], int dst[][N]);

int main(int argc, char *argv[]){
    srand(time(NULL));
    int matrix[N][N], newMatrix[N][N], G = 0;

    
    // inizializza(matrix);
    for(int i = 0; i < N; i++){
        for(int j = 0; j < N; j++){
            scanf("%d ", &matrix[i][j]);
        }
    }
    copyMatrix(matrix, newMatrix);

    scanf("%d ", &G);
    // stampa(matrix);

    for(; G > 0; G--){
        nuovaGenerazione(matrix, newMatrix);
        copyMatrix(newMatrix, matrix);
    }
    stampa(newMatrix);

    return 0;
}

void stampa(int m[][N]){
    for(int i = 0; i < N; i++){
        for(int j = 0; j < N; j++) m[i][j] ? printf("#") : printf(".");
        printf("\n");
    }
}


void inizializza(int m[][N]){
    for(int i = 0; i < N; i++){
        for(int j = 0; j < N; j++) m[i][j] = (rand() % 2);
    }
}

int vicini(int m[][N], int row, int col){
    int alive = 0;

    for(int i = row-1; i <= row+1; i++){
        for(int j = col-1; j <= col+1; j++){
            if(i != row || j != col) if(i < N && j < N && i >= 0 && j >= 0 && m[i][j] == 1){
                alive++;
            }
        }
    }

    return alive;
}

void nuovaGenerazione(int m[][N], int newM[][N]){
    int v;
    for(int i = 0; i < N; i++){
        for(int j = 0; j < N; j++){
            v = vicini(m, i, j);
            // printf("%d - %d - ", m[i][j], v);
            newM[i][j] = m[i][j];
            if(m[i][j] == 1 && v < 2) newM[i][j] = 0;
            if(m[i][j] == 1 && v == 2) newM[i][j] = 1; 
            if(m[i][j] == 1 && v == 3) newM[i][j] = 1; 
            if(m[i][j] == 0 && v == 3) newM[i][j] = 1; 
            if(m[i][j] == 1 && v > 3) newM[i][j] = 0;
            // printf("%d\n", m[i][j]);
            // printf("-\n");
        }
    }
}

void copyMatrix(int src[][N], int dst[][N]){
    for(int i = 0; i < N; i++){
        for(int j = 0; j < N; j++){
            dst[i][j] = src[i][j];
        }
    }
}