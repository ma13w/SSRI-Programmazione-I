#include <stdlib.h>
#include <stdio.h>

void bubbleSort(double *arr, int len){
    int scambio = 1;
    double temp;

    while(scambio){
        scambio = 0;
        for(int i = 0; i < len-1; i++){
            if(arr[i] > arr[i+1]){
                temp = arr[i];
                arr[i] = arr[i+1];
                arr[i+1] = temp;

                scambio = 1;
            }
        }
    }
}

void loadArray(double *arr, int len){
    for(int i = 0; i < len; i++){
        printf("Numero: ");
        scanf("%lf", &arr[i]);
    }
}

void printArray(double *arr, int len){
    for(int j = 0; j < len; j++){
        printf("%d) N: %g\n", j, arr[j]);
    }
}

int menu(){
    int input;

    printf("\n---------- MENU ----------\n");
    printf("1. Inserisci un elenco double\n");
    printf("2. Ordina elenco\n");
    printf("3. Visualizza elenco\n");
    printf("4. Aggiungi elementi\n");
    printf("5. Termina\n");
    scanf("%d", &input);
    printf("\n");

    return input;
}

int main(){
    int len, input, flag_caricato = 0, temp;
    do{
        printf("Quanti valori double vuoi inserire (non zero): ");
        if(scanf("%d", &len) != 1) return -1;
    }while(len < 0);

    double *array = (double *)malloc(len*sizeof(double));

    do{
        input = menu();
        switch(input){
            case 1:{
                if(flag_caricato != 0) {
                    free(array);
                    flag_caricato = 0;
                    do{
                        printf("Quanti valori double vuoi inserire (non zero): ");
                        if(scanf("%d", &len) != 1) return -1;
                    }while(len < 0);

                    array = (double *)malloc(len*sizeof(double));
                }
                loadArray(array, len);
                flag_caricato = 1;
                break;
            }
            case 2:{
                if(flag_caricato != 0) bubbleSort(array, len);
                else printf("Errore! Devi caricare prima l'array\n");
                break;
            }
            case 3:{
                if(flag_caricato != 0) printArray(array, len);
                else printf("Errore! Devi caricare prima l'array\n");
                break;
            }
            case 4:{
                if(flag_caricato != 0){
                    do{
                        printf("Quanti valori double vuoi inserire (non zero): ");
                        if(scanf("%d", &temp) != 1) return -1;
                    }while(temp < 0);

                    array = (double *)realloc(array, (len+temp)*sizeof(double));
                    loadArray(array+len, temp);
                    len += temp;
                }
                else printf("Errore! Devi caricare prima l'array\n");
                break;
            }
            case 5:{
                printf("Uscita...\n");
                free(array);
                break;
            }
            default:{
                printf("Comando non riconosciuto\n");
            }
        }
    }while(input != 5);
    
    printf("\n\n");
    return 0;
}