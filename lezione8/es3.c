#include <stdio.h>
#include <stdlib.h>

#define TASSO 3/100

void menu(char *choose){
    printf("1. Visualizza saldo\n");
    printf("2. Deposito\n");
    printf("3. Prelievo\n");
    printf("4. Calcolo interesse\n");
    printf("5. Esci\n");
    
    printf("> ");
    *choose = getchar();
    while(getchar() != '\n');
}

void read_double(char msg[], double *n){
    printf("%s", msg);
    scanf("%lf", n);
    while(getchar() != '\n');
}

void read_int(char msg[], int *n){
    printf("%s", msg);
    scanf("%d", n);
    while(getchar() != '\n');
}

void view(double saldo, char msg[]){
    printf("%s %.2f", msg, saldo);
}

void deposita(double *saldo){
    double dep;
    read_double("Inserisci il saldo da depositare: ", &dep);
    if(dep <= 0) printf("Errore: Inserisci un numero positivo");
    else *saldo += dep;
}

void preleva(double *saldo){
    double prelievo;
    read_double("Inserisci il saldo da prelevare: ", &prelievo);

    if(prelievo <= 0) printf("Errore: Inserisci un numero positivo");
    else if(prelievo > *saldo) printf("Errore: Non hai abbastanza saldo");
    else *saldo -= prelievo;
}

void interesse(double saldo){
    int anni;
    read_int("Inserisci per quanti anni terrai i soldi sul conto: ", &anni);
    if(anni <= 0) printf("Errore: Impossibile eseguire questa operazione su un saldo negativo");
    else printf("Interesse ipotetico: %.2f", saldo*anni*TASSO);
}

int main(){
    double saldo;
    char choose;

    read_double("Inserisci il tuo saldo iniziale: ", &saldo);

    do{
        menu(&choose);
        
        switch(choose){
            case '1':
                view(saldo, "Saldo: ");
                break;
            case '2':
                deposita(&saldo);
                break;
            case '3':
                preleva(&saldo);
                break;
            case '4':
                interesse(saldo);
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

