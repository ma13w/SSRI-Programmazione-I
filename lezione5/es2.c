#include <stdio.h>

int main(){
    char c1, c2;

    printf("Inserisci un carattere: ");
    c1 = getchar();
    while(getchar() != '\n');

    printf("Inserisci un carattere: ");
    c2 = getchar();
    while(getchar() != '\n');


    printf("Carattere 1: %c\nCarattere 2: %c\n\n", c1, c2);


    return 0;
}