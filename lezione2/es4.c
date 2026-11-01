#include <stdio.h>

int main(void){
    int a,b;
    int iterazioni = 0;

    printf("Inserisci due numeri interi per calcolare il m.c.d (a b): ");

    int rtl_val = scanf("%d %d", &a, &b);
    if(rtl_val != 2){
        printf("Inserisci un numero intero valido!");
        return 1;
    }

    if(a <= 0 || b <= 0) return -1;

    if(b>a){
        int temp = b;
        b = a;
        a = temp;
    }

    printf("Il m.c.d. di %d e %d e': ",a,b);

    while (a != b)
    {
        if (a > b) a=a-b;
        else b=b-a;

        iterazioni++;
    }

    printf("MCD: %d\n",a);
    printf("Numero di iterazioni: %d\n", iterazioni);
    return 0;
}