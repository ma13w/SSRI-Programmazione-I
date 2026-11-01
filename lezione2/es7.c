#include <stdio.h>

int main(){
    int n;
    int sum = 0;

    do{
        printf("Inserisci un numero intero: ");
        if(scanf("%d", &n) != 1){
            printf("Inserisci un numero intero valido!");
            return -1;
        }
    }while(n < 1);

    for(int i = 0; i < n +1; i++){
        sum += i*i*i;
    }

    printf("La somma dei primi %d numeri naturali è (ciclo): %d\n", n, sum);
    printf("La somma dei primi %d numeri naturali è (formula): %d\n", n, ((n*n)*((n+1)*(n+1)))/4);

    return 0;
}