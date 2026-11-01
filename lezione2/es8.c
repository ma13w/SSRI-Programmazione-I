#include <stdio.h>
#include <math.h>

int main(){
    double a, b, c, delta, x1, x2;

    printf("Programma per calcolare ax^2 + bx + c = 0\n\n");

    do{
        printf("Inserisci il coefficiente 'a' reale: ");

        if (scanf("%lf", &a) != 1) {
            printf("Errore: inserisci un numero reale valido!\n");
            return 1;
        }

        if (a == 0) {
            printf("Il coefficiente deve essere diverso da zero!\n");
        }

    }while(a == 0);

    printf("Inserisci il coefficente 'b' reale: ");
    if(scanf("%lf", &b) != 1){
        printf("Inserisci un numero reale valido!\n");
        return -1;
    }

    printf("Inserisci il coefficente 'c' reale: ");
    if(scanf("%lf", &c) != 1){
        printf("Inserisci un numero reale valido!\n");
        return -1;
    }

    delta = b*b - 4*a*c;
    printf("Delta: %g\n\n", delta);

    if(delta > 0){
        x1 = (-b + sqrt(delta))/(2*a);
        x2 = (-b - sqrt(delta))/(2*a);
        
        printf("L'equazione ha due soluzioni reali distinte:\n");
        printf("x1 = %g\n", x1);
        printf("x2 = %g\n", x2);
    }
    else if(delta == 0){
        x1 = (-b + sqrt(delta))/(2*a);

        printf("L'equazione ha una soluzione reale doppia:\n");
        printf("x = %g\n", x1);
    }
    else if(delta < 0) printf("L'equazione non ammette soluzioni reali distinte");


    return 0;
}