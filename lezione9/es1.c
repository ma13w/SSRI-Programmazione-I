#include <stdio.h>
#include <string.h>

void reverse(char *s1, char *s2);

int main(){
    char str1[BUFSIZ], str2[BUFSIZ];

    printf("Inserisci una stringa: ");
    if(fgets(str1, BUFSIZ, stdin) == NULL){
        printf("Errore di lettura!\n");
        return -1;
    }
    str1[strcspn(str1, "\n")] = '\0';

    reverse(str1, str2);
    printf("REV: %s", str2);

    printf("\n\n");
    return 0;
}

void reverse(char *s1, char *s2){
    int len = 0, i;
    for(; s1[len] != '\0'; len++);

    for(i = len-1; i >= 0; i--) s2[len-i-1] = s1[i];
    s2[len-i-1] = '\0';
}