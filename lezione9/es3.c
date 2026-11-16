#include <stdio.h>
#include <string.h>

void reverse(char *s1, char *s2);
int equals(char *s1, char *s2);
int palindroma(char *s);
int palindroma_standalone(char *s);

int main(){
    char str1[BUFSIZ];

    printf("Inserisci una stringa: ");
    if(fgets(str1, BUFSIZ, stdin) == NULL){
        printf("Errore di lettura!\n");
        return -1;
    }
    str1[strcspn(str1, "\n")] = '\0';


    if(palindroma(str1) != -1) printf("Palindroma\n");
    else printf("NON Palindroma\n");

    if(palindroma_standalone(str1) != -1) printf("Palindroma\n");
    else printf("NON Palindroma\n");

    printf("\n\n");
    return 0;
}

void reverse(char *s1, char *s2){
    int len = 0, i;
    for(; s1[len] != '\0'; len++);

    for(i = len-1; i >= 0; i--) s2[len-i-1] = s1[i];
    s2[len-i-1] = '\0';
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

int palindroma(char *s){
    char s_temp[BUFSIZ];
    reverse(s, s_temp);
    return equals(s, s_temp);
}

int palindroma_standalone(char *s){
    int len;
    for(len = 0; s[len] != '\0'; len++);
    for(int i = 0; i <= len/2; i++)
        if(s[i] != s[len-i-1]) return -1;

    return 1;
}
