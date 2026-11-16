#include <stdio.h>
#include <stdlib.h>

#define TASSO 3/100

char menu(){
    char choose;
    printf("1. Visualizza saldo\n");
    printf("2. Deposito\n");
    printf("3. Prelievo\n");
    printf("4. Calcolo interesse\n");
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

int read_int(char msg[]){
    int n;
    printf("%s", msg);
    scanf("%d", &n);
    while(getchar() != '\n');

    return n;
}

void view(double saldo, char msg[]){
    printf("%s %.2f", msg, saldo);
}

double deposita(){
    double dep = read_double("Inserisci il saldo da depositare: ");
    if(dep <= 0) return -1;
    else return dep;
}

double preleva(double saldo){
    double prelievo = read_double("Inserisci il saldo da prelevare: ");
    if(prelievo <= 0) return -1;
    else if(prelievo > saldo) return -2;
    else return prelievo;
}

double interesse(double saldo){
    int anni = read_int("Inserisci per quanti anni terrai i soldi sul conto: ");
    if(anni <= 0) return -1;
    else return saldo*anni*TASSO;
}

int main(){
    double saldo, tmp;
    char choose;

    saldo = read_double("Inserisci il tuo saldo iniziale: ");

    do{
        choose = menu();
        
        switch(choose){
            case '1':
                view(saldo, "Saldo: ");
                break;
            case '2':
                tmp = deposita();
                if (tmp == -1) printf("Errore: Inserisci un numero positivo");
                else{
                    saldo += tmp;
                    view(saldo, "Saldo: ");
                }

                break;
            case '3':
                tmp = preleva(saldo);
                if (tmp == -1) printf("Errore: Inserisci un numero positivo");
                if (tmp == -2) printf("Errore: Non hai abbastanza saldo");
                else{
                    saldo -= tmp;
                    view(saldo, "Saldo: ");
                }

                break;
            case '4':
                if(saldo >= 0){
                    tmp = interesse(saldo);
                    view(tmp, "Interesse ipotetico: ");    
                }else printf("Errore: Impossibile eseguire questa operazione su un saldo negativo");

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

