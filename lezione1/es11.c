#include <stdio.h>
#include <stdlib.h>


int main(){
    int num1, num2;
    char extra;
    
    printf("Inserisci un numero intero: ");
    if(scanf("%d%c", &num1, &extra) != 1 && extra != '\n'){
        printf("Errore: devi inserire un numero intero.\n");
        return 1;
    }

    printf("Inserisci un secondo numero intero: ");
    if(scanf("%d%c", &num2, &extra) != 1 && extra != '\n'){
        printf("Errore: devi inserire un numero intero.\n");
        return 1;
    }
    
    if((num1*num2) >= 0) printf("\nIl risultato della moltiplicazione è positivo\n");
    else printf("\nIl risultato della moltiplicazione è negativo\n");

    printf("Il risultato è: %d\n", num1*num2);

    return 0;
}