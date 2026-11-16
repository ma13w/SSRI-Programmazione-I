#include <stdio.h>

int main(){
    char a[] = "Galileo Galilei";
    char b[] = "Alessandro Manzoni";

    char *px, *py;

    px = a;
    py = b;

    printf("PX punta a: %p\n", px);
    printf("Valore di px: %s\n", px);
    printf("Indirizzo di px: %p\n", &px);

    printf("\nPY punta a: %p\n", py);
    printf("Valore di py: %s\n", py);
    printf("Indirizzo di py: %p\n", &py);

    char *tmp;
    tmp = px;
    px = py;
    py = tmp;

    printf("\n\n--------------\nPX punta a: %p\n", px);
    printf("Valore di px: %s\n", px);
    printf("Indirizzo di px: %p\n", &px);

    printf("\nPY punta a: %p\n", py);
    printf("Valore di py: %s\n", py);
    printf("Indirizzo di py: %p\n", &py);

    return 0;
}