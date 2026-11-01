#include <stdio.h>

int main(){
    double n1, n2;
    int choose;

    printf("Inserisci due numeri reali (a b)\n>>> ");
    if(scanf("%lf %lf", &n1, &n2) != 2){
        printf("Inserire due numeri reali!");
        return -1;
    }

    do{
        printf("Scegli l'operazione:\n1. Somma\n2. Sottrazione\n3. Moltiplicazione\n4. Divisione\n5. Uscita\n>>> ");
        if(scanf("%d", &choose) != 1){
            printf("Inserire un numero intero!");
            return -1;
        }

        switch(choose){
            case 1: {
                printf("%g + %g = %g\n", n1, n2, n1+n2);
                break;
            }
            case 2: {
                printf("%g - %g = %g\n", n1, n2, n1-n2);
                break;
            }
            case 3: {
                printf("%g * %g = %g\n", n1, n2, n1*n2);
                break;
            }
            case 4: {
                if(n2 == 0) printf("Impossibile dividere per zero\n");
                else printf("%g / %g = %g\n", n1, n2, n1/n2);
                break;
            }
            case 5: {
                break;
            }
            default: {
                printf("Scelta non valida\n");
            }
        }
    }while(choose != 5);

    return 0;
}