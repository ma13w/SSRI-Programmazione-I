#include <stdio.h>
#include <float.h>

#define EXIT_NUM 3.14

void calcola_stats(double *somma, double *min, double *max, double n){
    *somma += n;

    if(n < *min) *min = n;
    if(n > *max) *max = n;
}

int main(){
    double n_input, somma = 0, min = DBL_MAX, max = DBL_MIN;

    do{
        printf("Inserisci un numero diverso da %g\n> ", EXIT_NUM);
        if(scanf("%lf", &n_input) != 1) return -1;

        if(n_input != EXIT_NUM){
            calcola_stats(&somma, &min, &max, n_input);
            printf("Somma: %.2f, Min: %.2f, Max: %.2f\n", somma, min, max);
        }

    }while(n_input != EXIT_NUM);


    return 0;
}