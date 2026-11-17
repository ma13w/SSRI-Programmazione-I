#include <stdio.h>
#include <string.h>

void reverseEasy(char *s, char* srev){
    int length, c;
    char *end = s;
    length = strlen(s);
    for (c = 0; c < length - 1; c++)
        end++;

    for (c = 0; c < length; c++){
        *srev = *end;
        srev++;
        end--;
    }

    *srev = '\0';
}

void reverse(char * s, char * t){
    int i = 0, j = 0;
    //Eliminare: int cont = 0;
    while(*(s+i) != '\0') i++; 
    
    *(t+1) = '\0';
    while(i > 0){
        t[j] = s[i - 1];
        j++;
        i--;
        //Eliminare: cont++;
    }
}

int main(){
    char s1[BUFSIZ] = "Zuzzurellone\0yyyyy";
    float palle = 19023129381290312.12;
    char s2[BUFSIZ] = "yyyyyyyyyyyyyyyyyyy";

    reverseEasy(s1, s2);
    printf("STRING: %s\n", s2);
    printf("LEN: %d\n", strlen(s2));

    reverse(s1, s2);
    printf("STRING: %s\n", s2);
    printf("LEN: %d\n", strlen(s2));

    return 0;
}
