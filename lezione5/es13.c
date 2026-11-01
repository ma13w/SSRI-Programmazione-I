#include <stdio.h>
#include <math.h>

#define N 1024

int main(){
    double arr[N], media = 0, varianza = 0, temp;
    int n_elem, scambio, i;

    do{
        printf("Inserisci quanti numeri inserire: ");
        scanf("%d", &n_elem);
    }while(n_elem < 0);

    for(i = 0; i < n_elem; i++){
        printf("Inserisci un numero: ");
        scanf("%lf", &arr[i]);
        media += arr[i];
    }
    media /= n_elem;
    
    for(i = 0; i < n_elem; i++) varianza += pow(arr[i]-media, 2);
    varianza /= n_elem;
    
    scambio = 1;
    while(scambio){
        scambio = 0;
        for(i = 0; i <= n_elem-2; i++){
            if(arr[i] > arr[i+1]){
                temp = arr[i];
                arr[i] = arr[i+1];
                arr[i+1] = temp;

                scambio = 1;
            }
        }
    }

    printf("\nArray ordinato: ");
    for(i = 0; i < n_elem; i++) printf("%.2f ", arr[i]);

    printf("\n\nLa media dei numeri inseriti è: %g\n", media);
    printf("La varianza dei numeri inseriti è: %g\n", varianza);
    printf("Lo scarto quadratico medio dei numeri inseriti è: %g\n", sqrt(varianza));
    
    if(n_elem%2 == 0) printf("La mediana dei numeri inseriti sono: %g e %g\n", arr[n_elem/2-1], arr[n_elem/2]);
    else printf("La mediana dei numeri inseriti è: %g\n", arr[n_elem/2]);


    printf("\n\n");
    return 0;
}