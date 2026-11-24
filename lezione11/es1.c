#include <stdio.h>
#include <stdlib.h>

int lung(char *x);

int main(){
    char str[] = {"Esercizio"};

    printf("----- ESERCIZIO 1: %s -----\n", str);
    printf("LUNG: %d\n", lung(str));

    return 0;
}

int lung(char *x){
    if(x == NULL) return -1;
    if(*x == '\0') return 0;

    return 1 + lung(x+1);
}
