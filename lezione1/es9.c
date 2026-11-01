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

    printf("\nLa somma dei due numeri è: %d\n", num1+num2);
    printf("La sottrazione dei due numeri è: %d\n", num1-num2);
    printf("Il prodotto dei due numeri è: %d\n", num1*num2);

    if(num2==0) printf("Impossibile eseguire il resto e la divisione per 0\n");
    else {
        printf("La divisione dei due numeri è: %d\n", num1/num2);
        printf("Il resto tra la divisione dei due numeri è: %d\n", num1%num2);
    }

    return 0;
}