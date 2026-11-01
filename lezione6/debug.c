#include <stdio.h>
#define NOT_FOUND -1

// TROVA IL MASSIMO DIVISORE DI K | MINORE DI N
int main(){
    int n, k, i, result = NOT_FOUND;

    do{
        printf("Inserisci n e k separati da spazio (n<k): ");
        scanf("%d %d", &n, &k);
    }while(n <= 0 || k <= 0);

    for(i = n-1; i > 0 && result == NOT_FOUND; i--)
        if(k % i == 0) result = i;

    if(result == -1) printf("Non ho trovato nessun divisiore.");
    else printf("Il massimo divisore: %d\n", result);

    return 0;
}

