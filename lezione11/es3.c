#include <stdio.h>
#include <stdlib.h>

int C(int n);

int main(){
    int n;

    do{
        printf("Inserisci un numero positivo: ");
        scanf("%d", &n);
    }while(n < 0);
    
    printf("Catalan(%d) = %d\n", n, C(n));

    return 0;
}

int C(int n){
    if(n == 0) return 1;
    return (2*(2*n-1)*C(n-1))/(n+1);
}