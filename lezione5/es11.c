#include <stdio.h>

#define N 5

int main(){
    int v[N], scambio, i, temp;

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
            }
        }
    }

    printf("\nArray ordinato: ");
    for(i = 0; i < N; i++) printf("%d ", v[i]);

    printf("\n\n");
    return 0;
}