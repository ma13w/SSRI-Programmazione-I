#include <stdio.h>
#include <stdlib.h>

int D(int m, int n){
    if(n == 0 || m == 0) return 1;
    return D(m - 1, n) + D(m, n - 1) + D(m - 1, n - 1);
}

int main(){
    int m, n;
    do{
        printf("Inserisci un numero positivo: ");
        scanf("%d", &n);
    }while(n < 0);
    do{
        printf("Inserisci un numero positivo: ");
        scanf("%d", &m);
    }while(m < 0);
    
    for(int r = 0; r <= m; r++){
        for(int c = 0; c <= n; c++) printf("%d\t", D(r, c));
        printf("\n");
    }
    
    return 0;
}