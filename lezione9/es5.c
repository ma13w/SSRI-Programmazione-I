#include <stdio.h>
#include <string.h>

void clean(char *s, char *t);
void clean_param(char *s, char *t, char c);
void clean_params(char *s, char *t, char *u);

int main(){
    char str1[BUFSIZ], str2[BUFSIZ];

    printf("Inserisci una stringa: ");
    if(fgets(str1, BUFSIZ, stdin) == NULL){
        printf("Errore di lettura!\n");
        return -1;
    }
    str1[strcspn(str1, "\n")] = '\0';

    clean(str1, str2);
    printf("Risultato: %s\n", str2);

    clean_param(str1, str2, 'c');
    printf("Risultato: %s\n", str2);

    clean_params(str1, str2, "abc");
    printf("Risultato: %s", str2);

    printf("\n\n");
    return 0;
}

void clean(char *s, char *t){
    for(; *s != '\0'; s++)
        if(*s != ' '){
            *t = *s;
            t++;
        }

    *t = '\0';
}

void clean_param(char *s, char *t, char c){
    for(; *s != '\0'; s++)
        if(*s != c){
            *t = *s;
            t++;
        }
    
    *t = '\0';
}

void clean_params(char *s, char *t, char *u){
    int i, found;

    for(; *s != '\0'; s++){
        found = 0;
        for(i = 0; u[i] != '\0'; i++) if(*s == u[i]) found = 1;
        if(!found){
            *t = *s;
            t++;
        }
    }

    *t = '\0';
}