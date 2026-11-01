#include <stdio.h>

int main(){
    char frase[20];

    printf("Inserisci una frase: ");
    fgets(frase, sizeof(frase), stdin);
    printf("Frase inserita dall'utente: '%s'\n\n", frase);

    return 0;
}