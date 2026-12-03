#include <stdio.h>
#include <stdlib.h>

#define MAX_STR_LEN 200

void cifra(char *s, char *enc, int k){
    k = k % 26;
    int i = 0;
    for(; s[i] != '\0'; i++){
        if(s[i] >= 'a' && s[i] <= 'z'){
            if(s[i]+k > 'z') enc[i] = s[i] + k - 26;
            else if(s[i]+k < 'a') enc[i] = s[i] + k + 26;
            else enc[i] = (s[i] + (k));
        }else if(s[i] >= 'A' && s[i] <= 'Z'){
            if(s[i]+k > 'Z') enc[i] = s[i] + k - 26; 
            else if(s[i]+k < 'A') enc[i] = s[i] + k + 26; 
            else enc[i] = (s[i] + (k));
        }else enc[i] = s[i];
    }
    enc[i] = '\0';
}

void decifra(char *s, char *enc, int k){
    k = k % 26;
    int i = 0;
    for(; s[i] != '\0'; i++){
        if(s[i] >= 'a' && s[i] <= 'z'){
            if(s[i]-k > 'z') enc[i] = s[i] - k - 26;
            else if(s[i]-k < 'a') enc[i] = s[i] - k + 26;
            else enc[i] = (s[i] - (k));
        }else if(s[i] >= 'A' && s[i] <= 'Z'){
            if(s[i]-k > 'Z') enc[i] = s[i] - k - 26; 
            else if(s[i]-k < 'A') enc[i] = s[i] - k + 26; 
            else enc[i] = (s[i] - (k));
        }else enc[i] = s[i];
    }
    enc[i] = '\0';
}


int main(int argc, char *argv[]){
    char str[MAX_STR_LEN], enc[BUFSIZ], choose;
    int key;
    
    choose = getchar();
    while(getchar() != '\n');

    // if(fgets(buff, BUFSIZ, stdin) == NULL) return -1;
    // key = atoi(buff);
    scanf("%d ", &key);

    if(fgets(str, sizeof(str), stdin) == NULL) return -1;

    if(choose == 'C') cifra(str, enc, key);
    else if(choose == 'D') decifra(str, enc, key);
    
    printf("%s\n", enc);
    return 0;
}