#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

struct carta{
    int valore;
    char seme[20];
    struct carta *next;
};

int randInt(int min, int max) {
    return min + rand() % (max - min + 1);
}

void caricaMazzo(FILE *fptr, struct carta *mazzo, int n_carte){
    for(int i = 0; i < n_carte; i++){
        fscanf(fptr, "%19s %d\n", mazzo->seme, &mazzo->valore);
        // printf("%s - %d - %p\n", mazzo->seme, mazzo->valore, mazzo);
        mazzo++;
    }
}

void shuffle(struct carta *mazzo, int n_carte){
    struct carta temp;
    int newIndex;

    for(int i = 0; i < n_carte - 1; i++){
        newIndex = randInt(i, n_carte-1); // ESAME: rand(i, x) e non rand(0, x) per l'algoritmo Fisher-Yates

        temp = mazzo[i];
        mazzo[i] = mazzo[newIndex];
        mazzo[newIndex] = temp;
    }
}


int main(){
    srand(time(NULL));
    char src[BUFSIZ] = "mazzo.txt", dst[BUFSIZ] = "mazzo.aut";
    int n_carte;

    scanf("%s", src);
    scanf("%s", dst);

    FILE *fptr_src = fopen(src, "r");
    if(fptr_src == NULL) return -1;
    fscanf(fptr_src, "%d\n", &n_carte);
    struct carta *mazzo = (struct carta*)malloc(n_carte * sizeof(struct carta));
    if(mazzo == NULL) return -1;

    caricaMazzo(fptr_src, mazzo, n_carte);
    shuffle(mazzo, n_carte);

    FILE *fptr_dst = fopen(dst, "w");
    if(fptr_dst == NULL) return -1;

    fprintf(fptr_dst, "%d\n", n_carte);
    
    for(int i = 0; i < n_carte; i++){
        fprintf(fptr_dst, "%s %d\n", mazzo[i].seme, mazzo[i].valore);
    }

    free(mazzo);
    fclose(fptr_src);
    fclose(fptr_dst);
    return 0;   
}