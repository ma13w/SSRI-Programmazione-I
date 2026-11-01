#include <stdio.h>

// Poi ottimizzare per avere meno variabili possibili
// Invia una alla volta, e la stampa solo se non la ha mai vista
// Numeri da 1 a 9, zero termina

int isquadrato(int x){
    if (x < 0) return 0; 
    int r = (int)sqrt(x);
    return r * r == x;
}

int main(){
    int n, r, tot = 0;

    do{
        printf("Numero: ");
        scanf("%d", &n);
        
        r = tot - n*n;
        if(r < 0){
            tot += n*n;
            printf("%d\n", n);
        }else if(isquadrato(n)){

        }

        
    }while(1);

    return 0;
}



/*

1 -> 1
2 -> 4
3 -> 9
4 -> 16
5 -> 25
6 -> 36
7 -> 49
8 -> 64
9 -> 81

tot = 0
tot - 16 < 0 STAMPA
tot = 16

tot = 16
tot - 16 < 0 NO
tot - 16 è quadrato -> NO
tot = 16

tot = 16
tot - 4 < 0 NO
tot - 4 non è quadrato -> STAMPA
tot = 20

*/