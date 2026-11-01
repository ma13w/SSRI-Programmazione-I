#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define N 20

int main(){
    char str[N];

    printf("Inserisci una stringa: ");
    fgets(str, sizeof(str), stdin);

    for(int i = 0; i < strlen(str)-1; i++) printf("%c", toupper(str[i]));
    printf("\n\n");

    for(int i = 0; i < strlen(str)-1; i++) (str[i] >= 97 && str[i] <= 123) ? printf("%c", str[i]-32) : printf("%c", str[i]);
    printf("\n\n");
    
    return 0;
}