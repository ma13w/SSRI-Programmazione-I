#include <stdio.h>
#include <ctype.h>

int main(){
    char c;
    int choose;

    printf("Inserisci un carattere alfabetico\n>>> ");
    c = getchar();
    
    if(!isalpha(c)){
        printf("Carattere non valido!");
        return -1;
    }

    printf("Inserire 0 per eseguire una conversione in maiuscola\n");
    printf("Inserire 1 per eseguire una conversione in minuscola\n>>> ");
    scanf("%d", &choose);

    if(choose == 0){
        if(islower(c)) printf("Carattere: %c\n", c-32);
        else printf("Carattere: %c\n", c);
    }else if(choose == 1){
        if(isupper(c)) printf("Carattere: %c\n", c+32);
        else printf("Carattere: %c\n", c);
    }else{
        printf("Scelta non valida!\n");
    }

    return 0;
}