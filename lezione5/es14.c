#include <stdio.h>
#include <string.h>

int main(){
    char str[20];
    int tot = 0, counter = 0;

    do{
        printf("Inserisci una stringa: ");
        fgets(str, sizeof(str), stdin);

        tot += strlen(str)-1;
        counter++;
    }while(str[0] != '\n');

    printf("\nMedia lunghezza stringhe: %d caratteri\n", tot/(counter-1));

    return 0;
}