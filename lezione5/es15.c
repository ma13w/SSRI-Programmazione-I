#include <stdio.h>
#include <string.h>

int main(){
    char str[20];
    int max_len = 0;

    do{
        printf("Inserisci una stringa: ");
        fgets(str, sizeof(str), stdin);

        if(strlen(str)-1 > max_len) max_len = strlen(str)-1;
    }while(str[0] != '\n');

    printf("\nStringa più lunga ha: %d caratteri\n", max_len);

    return 0;
}