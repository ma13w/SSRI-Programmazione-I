#include <stdio.h>

int main(void){
    int a,b;

    printf("Inserisci due numeri interi per calcolare il m.c.d, separati da spazio, tale che a>b: ");

    int rtl_val = scanf("%d %d", &a, &b);
    if(rtl_val != 2){
        printf("Inserisci un numero intero valido!");
        return 1;
    }

    printf("Il m.c.d. di %d e %d e': ",a,b);

    while (a != b)
    {
        if (a > b) a=a-b;
        else b=b-a;
    }

    printf("MCD: %d\n",a);
    return 0;
}