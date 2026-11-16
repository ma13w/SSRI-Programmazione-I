#include <stdio.h>

int main(){
    char str[55];
    int len;
    
    printf("Inserisci una frase: ");
    fgets(str, sizeof(str), stdin);

    for(len = 0; str[len] != '\0'; len++); // calcola la lunghezza della stringa "str"
    len -= 1; // tolgo il \n compreso nella fgets()

    printf("Frase inversa: ");
    for(; len > 0; len--) printf("%c", str[len-1]); // stampa i caratteri della stringa "str" dall'ultimo al primo

    printf("\n\n");
    return 0;
}