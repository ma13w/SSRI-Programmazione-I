#include <stdio.h>

int main(){
    short n_input, n, div, primi;
    int prodotto = 1;

    do{
        do{
            printf("Numero: ");
            scanf("%hd", &n_input);
        }while(n_input < 0 || n_input > 9);

        n = primi = 0;
        while(primi < n_input){
            div = 2;
            while(div < n && n % div != 0) div++;
            if(div == n) primi++;

            n++;
        }

        if(prodotto % (n-1) != 0){
            printf("STAMPA: %hd\n\n", n_input);
            prodotto *= (n-1);
        }
        
    }while(n_input != 0);

    return 0;
}

/*
EFFICIENZA DEL PROGRAMMA
- Variabili: 5
- Bit occupati 16*4 + 32 = 96

*/