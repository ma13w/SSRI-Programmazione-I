#include <stdio.h>
#include <string.h>

int main(){
    char str[20];
    int tot = 0;

    do{
        printf("Inserisci una stringa: ");
        fgets(str, sizeof(str), stdin);
        if(str[0] != '\n') printf("Stringa: %s", str);

        tot += strlen(str)-1;
    }while(str[0] != '\n');

    printf("\nL'utente ha inserito un totale di: %d caratteri\n", tot);

    return 0;
}