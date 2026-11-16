#include <stdio.h>
#include <string.h>

int equals(char *s1, char *s2);

int main(){
    char str1[BUFSIZ], str2[BUFSIZ];

    printf("Inserisci una stringa: ");
    if(fgets(str1, BUFSIZ, stdin) == NULL){
        printf("Errore di lettura!\n");
        return -1;
    }
    str1[strcspn(str1, "\n")] = '\0';

    printf("Inserisci una stringa: ");
    if(fgets(str2, BUFSIZ, stdin) == NULL){
        printf("Errore di lettura!\n");
        return -1;
    }
    str2[strcspn(str2, "\n")] = '\0';


    if(equals(str1, str2) != -1) printf("Uguali");
    else printf("Diverse");

    printf("\n\n");
    return 0;
}

int equals(char *s1, char *s2){
    int s1_len, s2_len;
    for(s1_len = 0; s1[s1_len] != '\0'; s1_len++);
    for(s2_len = 0; s2[s2_len] != '\0'; s2_len++);
    if(s1_len != s2_len) return -1;

    for(int i = 0; s1[i] != '\0' && s2[i] != '\0'; i++)
        if(s1[i] != s2[i]) return -1;

    return 1;
}