#include <stdio.h>
#include <string.h>

int main(){
    char frase[20];
    int i;

    printf("Inserisci una frase: ");
    fgets(frase, sizeof(frase), stdin);

    for(i = 0; frase[i] != '\0'; i++);

    printf("La tua frase è lunga: '%d'\n", i-1);
    printf("La tua frase è lunga: '%lu'\n\n", strlen(frase)-1);

    return 0;
}