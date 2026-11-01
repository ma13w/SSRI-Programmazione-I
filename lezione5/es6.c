#include <stdio.h>
#include <string.h>

int main(){
    char str[20];

    printf("Inserisci una stringa: ");
    fgets(str, sizeof(str), stdin);

    if(str[strlen(str)-2] == 'a' || str[strlen(str)-2] == 'e') printf("femmena");
    else if(str[strlen(str)-2] == 'o' || str[strlen(str)-2] == 'i') printf("maschio");
    else printf("Non lo so!");

    printf("\n\n");

    return 0;
}