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

int main(){
    int len;
    printf("Quanti valori double vuoi inserire: ");
    if(scanf("%d", &len) != 1) return -1;

    double *array = (double *)malloc(len*sizeof(double));

    loadArray(array, len);
    bubbleSort(array, len);
    printArray(array, len);
    

    printf("\n\n");
    return 0;
}