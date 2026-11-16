#include <stdio.h>

int main(){
    int a = 0, b = 1;
    int *px, *py;

    px = &a;
    py = &b;

    printf("PX punta a: %p\n", px);
    printf("Valore di px: %d\n", *px);
    printf("Indirizzo di px: %p\n", &px);

    printf("\nPY punta a: %p\n", py);
    printf("Valore di py: %d\n", *py);
    printf("Indirizzo di py: %p\n", &py);

    int *tmp;
    tmp = px;
    px = py;
    py = tmp;

    printf("\n\n--------------\nPX punta a: %p\n", px);
    printf("Valore di px: %d\n", *px);
    printf("Indirizzo di px: %p\n", &px);

    printf("\nPY punta a: %p\n", py);
    printf("Valore di py: %d\n", *py);
    printf("Indirizzo di py: %p\n", &py);

    return 0;
}