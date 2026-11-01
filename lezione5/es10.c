#include <stdio.h>
#include <math.h>

#define N 1024

int main(){
    double arr[N], media = 0, varianza = 0;
    int n_elem;

    do{
        printf("Inserisci quanti numeri inserire: ");
        scanf("%d", &n_elem);
    }while(n_elem < 0);

    for(int i = 0; i < n_elem; i++){
        printf("Inserisci un numero: ");
        scanf("%lf", &arr[i]);
        media += arr[i];
    }
    media /= n_elem;
    
    for(int i = 0; i < n_elem; i++) varianza += pow(arr[i]-media, 2);
    varianza /= n_elem;
    
    printf("\nLa media dei numeri inseriti è: %g\n", media);
    printf("La varianza dei numeri inseriti è: %g\n", varianza);
    printf("Lo scarto quadratico medio dei numeri inseriti è: %g\n\n", sqrt(varianza));

    return 0;
}