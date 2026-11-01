#include <stdio.h>
#include <ctype.h>

int main(){
    char c;

    printf("Inserisci un carattere: ");
    c = getchar();

    if(c >= 65 && c <= 90){
        printf("Il carattere %c è una lettera maiuscola\n", c);
    }
    else if(c >= 97 && c <= 122){
        printf("Il carattere %c è una lettera minuscola\n", c);
    }
    else{
        printf("Il carattere %c non è alfabetico\n", c);
    }

    if(isalpha(c)){
        if(isupper(c)) printf("Il carattere %c è una lettera maiuscola\n", c);
        else if(islower(c)) printf("Il carattere %c è una lettera minuscola\n", c);
    }else printf("Il carattere %c non è alfabetico\n", c);

    return 0;
}