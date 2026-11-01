#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define N 20

int main(){
    char str[N], sub[N];
    int flag = 0;

    printf("Inserisci una stringa: ");
    fgets(str, sizeof(str), stdin);
    str[strlen(str)-1] = '\0';

    printf("Inserisci una sotto-stringa: ");
    fgets(sub, sizeof(sub), stdin);
    sub[strlen(sub)-1] = '\0';

    if(strstr(str, sub) == NULL) printf("NO\n");
    else printf("SI\n"); 
    

    for(int i = 0; i < strlen(str)-1; i++){
        flag = 0;
        for(int j = 0; j < strlen(sub)-1; j++){
            if(str[i+j] == sub[j]) flag++;
            else break;
        }
        if(flag == strlen(sub)-1){
            printf("SI\n"); 
            return 0;
        }
    }
    printf("NO\n");


    return 0;
}