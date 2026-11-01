#include <stdio.h>

int main(){
    int a, b, aux;

    printf("Inserisci due numeri iteri per calcolare la MCD (a b): ");
    if(scanf("%d %d", &a, &b) != 2 || a == 0 || b == 0){
        printf("Inserire due nuemeri interi diversi da zero!\n");
        return -1;
    }

    if(a < 0 || b < 0){
        printf("Input non valido!");
        return -1;
    }

    printf("m.c.d.(%d, %d): ", a, b);
    while(b != 0){
        aux = b;
        b = a % b;
        a = aux;
    }

    printf("%d", a);

    printf("\n");
    return 0;
}