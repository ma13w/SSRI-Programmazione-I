#include <stdio.h>
#include <stdlib.h>

int occ(char *s, char c);

int main(){
    char str[] = {"Abdellone"};

    printf("----- ESERCIZIO 2: %s -----\n", str);
    printf("LUNG: %d\n", occ(str, 'z'));

    return 0;
}

int occ(char *s, char c){
    if(s == NULL) return -1;  
    if(*s == '\0') return 0;  

    // if(c == *s) return 1 + occ(s+1, c);
    // else return 0 + occ(s+1, c);

    return (c == *s) + occ(s+1, c);
}