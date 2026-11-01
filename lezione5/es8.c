#include <stdio.h>

#define N 5

int main(){
    double arr[N], tot = 0;

    for(int i = 0; i < N; i++){
        printf("Inserisci un numero: ");
        scanf("%lf", &arr[i]);
        tot += arr[i];
    }

    printf("\nLa media dei numeri inseriti è: %g", tot/N);

    return 0;
}