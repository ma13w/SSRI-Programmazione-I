#include <stdio.h>
#include <string.h>

int lex(char *s, char *t);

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

    if(lex(str1, str2) > 0) printf("%s precede %s", str1, str2); 
    else if(lex(str1, str2) < 0)printf("%s precede %s", str2, str1);
    else printf("Le stringhe sono uguali");
  
    printf("\n\n");
    return 0;
}

int lex(char *s, char *t){
    for(int i = 0; s[i] != '\0' && t[i] != '\0'; i++){
        if(s[i] < t[i]) return 1;
        else if(s[i] > t[i]) return -1;
    }

    return 0;
}