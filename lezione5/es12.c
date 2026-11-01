#include <stdio.h>

#define N 6

int main(){
    int v[N], scambio, i, temp, calc = 0;

    printf("Inserisci %d numeri separati da sapzio: ", N);
    for(i = 0; i < N; i++) scanf("%d", &v[i]);

    scambio = 1;
    while(scambio){
        scambio = 0;
        for(i = 0; i <= N-2; i++){
            if(v[i] > v[i+1]){
                temp = v[i];
                v[i] = v[i+1];
                v[i+1] = temp;

                scambio = 1;
                calc++;
            }
        }
    }

    printf("\nArray ordinato: ");
    for(i = 0; i < N; i++) printf("%d ", v[i]);

    printf("\n\nL'algoritmo ha scambiato %d volte", calc);
    printf("\nN^2/2 = %d", (N*N)/2);


    printf("\n\n");
    return 0;
}