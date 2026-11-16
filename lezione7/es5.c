#include <stdio.h>
#include <stdlib.h>

char menu(){
    char choose;
    printf("0. Inserisci operandi\n");
    printf("1. Addizione\n");
    printf("2. Sottrazione\n");
    printf("3. Moltiplicazione\n");
    printf("4. Divisione\n");
    printf("5. Esci\n");
    
    printf("> ");
    choose = getchar();
    while(getchar() != '\n');

    return choose;
}

double read_double(char msg[]){
    double n;
    printf("%s", msg);
    scanf("%lf", &n);
    while(getchar() != '\n');

    return n;
}

double somma(double a, double b){ 
    return a+b;
}
double sottrazione(double a, double b){ 
    return a-b;
}
double moltiplicazione(double a, double b){ 
    return a*b;
}
double divisione(double a, double b){ 
    return a/b; 
}

int main(){
    double a, b;
    char choose, flag = 0;

    do{
        choose = menu();
        // DEBUG: printf("Scelta fatta: %c\n", choose);
        switch(choose){
            case '0':
                a = read_double("Inserisci un numero: ");
                b = read_double("Inserisci un numero: ");
                flag = 1;
                break;
            case '1':
                if(flag == 0) printf("Errore: numeri mancanti!");
                else printf("Risultato: %.2f", somma(a,b));
                break;
            case '2':
                if(flag == 0) printf("Errore: numeri mancanti!");
                else printf("Risultato: %.2f", sottrazione(a,b));
                break;
            case '3':
                if(flag == 0) printf("Errore: numeri mancanti!");
                else printf("Risultato: %.2f", moltiplicazione(a,b));
                break;
            case '4':
                if(flag == 0) printf("Errore: numeri mancanti!");
                else if(b == 0) printf("Errore: impossibile dividere per zero!");
                else printf("Risultato: %.2f", divisione(a,b));
                break;
            case '5':
                printf("Uscita...");
                break;
            default:
                printf("Scelta non valida!");
        }

        printf("\n---------------\n\n");
    }while(choose != '5');

    return 0;
}

