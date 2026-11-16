#include <stdio.h>

int str_len(char str[]){
    int i = 0;
    while(str[i] != '\0') i++;

    return i;
}

int str_cpy(char dest[], char source[]){
    int i = 0;
    for(; source[i] != '\0'; i++) dest[i] = source[i];
    dest[i++] = '\0';

    return 1;
}

void strcpy_puntatori(char *dest, char *source){
    while(*source != '\0') *dest++ = *source++;
    *dest++ = *source++;
}

int main(){
    char a[25] = "Palle";
    char b[25] = "CiaoCiao";
    printf("lunghezza a: %d\n", str_len(a));
    printf("lunghezza b: %d\n", str_len(b));

    strcpy_puntatori(b , a);
    printf("\nstringa a: %s\n", a);
    printf("stringa b: %s\n", b);

    // printf("\npuntatore a: %p\n", &a);
    // printf("puntatore b: %p\n", &b);

    return 0;
}