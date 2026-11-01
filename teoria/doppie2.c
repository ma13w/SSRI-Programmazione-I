#include <stdio.h>

int main(){
    short n, tot_binario = 0, bit, temp, trovato, i;

    do{
        bit = 1;
        trovato = 0;

        do{
            printf("Numero: ");
            scanf("%hd", &n);
        }while(n < 0 || n > 9);

        temp = tot_binario;
        for(i = 0; temp > 0; i++){
            if(temp%2 == 1 && i+1 == n) trovato = 1; // temp%2 -> restituisce l'ultima cifra binaria del numero
            temp = temp / 2; // elimina il bit appena controllato, in altre parole scorre alla cifra successiva
        }

        for(i = 1; i < n; i++) bit = bit*2;

        if(trovato == 0){
            tot_binario += bit;
            printf("STAMPO: %hd\n\n", n);
        }
    }while(n != 0);

    return 0;
}

/*
EFFICIENZA DEL PROGRAMMA
- Variabili: 6
- Bit occupati 16*6 = 96

*/