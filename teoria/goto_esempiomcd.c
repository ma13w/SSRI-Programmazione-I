#include <stdio.h>

int main(){
    int x, y, r;

    printf("Calcolo dell'MCD secondo euclide con il goto\n");
    printf("Inserisci due numeri interi (x y): ");
    scanf("%d %d", &x, &y);

    modulo:
    r = x % y;
    if(r == 0) goto fine;
    x = y;
    y = r;
    goto modulo;

    fine:
    printf("MCD: %d\n", y);
    
    return 0;
}