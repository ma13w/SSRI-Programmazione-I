#include <stdio.h>
#include <string.h>

#define N 20

int main(){
    char str[N], c;
    double freq = 0;
    printf("Inserisci una stringa: ");
    fgets(str, sizeof(str), stdin);

    do{
        freq = 0;
        printf("Inserisci un carattere: ");
        c = getchar();

        if(c != '\n'){
            while(getchar() != '\n');

            for(int i = 0; i < strlen(str)-1; i++) if(str[i] == c) freq++;
            freq /= strlen(str)-1;

            printf("Frequenza del carattere %c, è di: %g\n\n", c, freq);
        }
    }while(c != '\n');

    return 0;
}