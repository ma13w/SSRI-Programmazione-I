#include <stdio.h>

#define N 1024

int main(){
    double arr[N], tot = 0;
    int max;

    do{
        printf("Inserisci quanti numeri inserire: ");
        scanf("%d", &max);
    }while(max < 0);

    for(int i = 0; i < max; i++){
        printf("Inserisci un numero: ");
        scanf("%lf", &arr[i]);
        tot += arr[i];
    }

    printf("\nLa media dei numeri inseriti è: %g\n\n", tot/max);

    return 0;
}