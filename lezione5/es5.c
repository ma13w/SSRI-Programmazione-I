#include <stdio.h>
#include <string.h>

int main(){
    char str[20], c;

    printf("Inserisci una stringa: ");
    fgets(str, sizeof(str), stdin);

    printf("Inserisci un carattere: ");
    c = getchar();

    (str[strlen(str)-2] == c) ? printf("Si'\n\n") : printf("No\n\n"); // -2 perchè: si conta da zero e \0

    return 0;
}