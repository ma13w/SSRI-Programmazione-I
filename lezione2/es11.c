#include <stdio.h>
#include <ctype.h>

int main(){
    char c;

    printf("Inserisci un carattere alfabetico: ");
    c = getchar();

    if(isalpha(c) && islower(c)) printf("Carattere modificato: %c\n", c-32);
    else printf("Carattere: %c\n", c);

    return 0;
}