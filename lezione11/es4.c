#include <stdio.h>
#include <stdlib.h>
// NON MI PIACE stampa + calcolo nella stessa funzione!!!

int C(int n);

int main(){
    int n;

    do{
        printf("Inserisci un numero positivo: ");
        scanf("%d", &n);
    }while(n < 0);
    
    printf("%d", C(n));


    return 0;
}

int C(int n){
    if(n == 0){
        printf("1, ");
        return 1;
    }
    
    int res = (2*(2*n-1)*C(n-1))/(n+1);
    printf("%d, ", res);
    return res;
}