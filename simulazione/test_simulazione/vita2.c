#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 10

struct Pattern {
    int height;
    int width;
    int *matrix;
    int riga;
    int colonna;
};

void stampa(int m[][N]);
int vicini(int m[][N], int row, int col);
void nuovaGenerazione(int m[][N], int newM[][N]);
void copyMatrix(int src[][N], int dst[][N]);
void inserisciPattern(int m[][N], struct Pattern);
int caricaPatterns(char *fileName, struct Pattern **ps);

int main(int argc, char *argv[]){
    int matrix[N][N], newMatrix[N][N], G = 0;
    char fileName[BUFSIZ];
    struct Pattern *patterns = NULL;

    // nome file
    scanf("%s", fileName);

    // numero di generazioni
    scanf("%d", &G);
    
    // inizializza(matrix);
    for(int i = 0; i < N; i++){
        for(int j = 0; j < N; j++){
            matrix[i][j] = 0;
        }
    }

    // printf("D: matrice inizializzata con successo!\n");

    int n_patterns = caricaPatterns(fileName, &patterns);
    if(n_patterns == -1){
        printf("Errore nell'apertura del file!\n");
        return 1;
    }else if(n_patterns == -2){
        printf("Errore nella malloc!\n");
        return 1;
    }

    // printf("D: patterns caricati con successo!\n");
    
    for(int i = 0; i < n_patterns; i++){
        // printf("D: patterns[i] = %p\n", (void*)patterns[i]);
        inserisciPattern(matrix, patterns[i]);
    }

    // printf("D: patterns inseriti con successo!\n");

    stampa(matrix);

    for(; G > 0; G--){
        nuovaGenerazione(matrix, newMatrix);
        copyMatrix(newMatrix, matrix);
        stampa(newMatrix);
    }

    for(int i = 0; i < n_patterns; i++) free(patterns[i].matrix);
    free(patterns);
    return 0;
}

void stampa(int m[][N]){
    for(int i = 0; i < N; i++){
        for(int j = 0; j < N; j++) m[i][j] ? printf("#") : printf(".");
        printf("\n");
    }
    printf("\n");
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

void inserisciPattern(int m[][N], struct Pattern p){
    for(int i = 0; i < p.height; i++){
        for(int j = 0; j < p.width; j++){
            int r = p.riga + i;
            int c = p.colonna + j;
            if(r >= 0 && r < N && c >= 0 && c < N){
                m[r][c] = p.matrix[i * p.width + j];
                // m[r][c] ? printf("#") : printf(".");
            }

        }
        // printf("\n");
    }
}

int caricaPatterns(char *fileName, struct Pattern **ps){
    FILE *fptr = fopen(fileName, "r");
    if(fptr == NULL){
        fclose(fptr);
        return -1;
    }

    int k;
    fscanf(fptr, "%d\n", &k);
    
    *ps = (struct Pattern *)malloc(k*sizeof(struct Pattern));
    if(*ps == NULL) {
        fclose(fptr);
        return -2;
    }


    int len;
    for(int i = 0; i < k; i++){
        fscanf(fptr, "%d %d\n", &(*ps)[i].height, &(*ps)[i].width);
        len = (*ps)[i].height*(*ps)[i].width;

        (*ps)[i].matrix = malloc(len*sizeof(int));
        if((*ps)[i].matrix == NULL) return -2;
        
        for(int j = 0; j < len; j++){
            fscanf(fptr, "%d ", &(*ps)[i].matrix[j]);
        }

        fscanf(fptr, "%d %d\n", &(*ps)[i].riga, &(*ps)[i].colonna);
    }

    fclose(fptr);
    return k;
}