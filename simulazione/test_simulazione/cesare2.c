#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct riga{
    char *str;
    int len;
};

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

int leggiRiga(struct riga *r, FILE *fptr, int max_len){
    if(fptr == NULL) return -1;
    if(feof(fptr)) return -2;

    char str[BUFSIZ];
    if(fgets(str, max_len, fptr) == NULL) return -3;

    r->str = (char *)malloc((strlen(str)+1)*sizeof(char));
    if(r->str == NULL) return -4;
    r->len = strlen(str);
    strcpy(r->str, str);

    // printf("\n-> riga: %s", r->str);

    return 0;
}


int main(int argc, char *argv[]){
    char fileName[BUFSIZ], enc[BUFSIZ], choose;
    int key;

    // SCELTA Cifar O Decifra
    choose = getchar();
    while(getchar() != '\n');

    // FILENAME
    scanf("%255s", fileName);

    // CHIAVE DI CIFRATURA o decifratura
    scanf("%d", &key);

    FILE *fptr = fopen(fileName, "r");
    if(fptr == NULL){
        printf("Errore lettura file: %s!\n", fileName);
        return -1;
    }
    
    int read_max_len = 0;
    fscanf(fptr, "%d\n", &read_max_len);
    while(getchar() != '\n');

    struct riga rs[BUFSIZ];
    int n_rs = 0;
    while(leggiRiga(&rs[n_rs], fptr, read_max_len) != -3){
        // printf("%s\n", r.str);
        if(choose == 'C') cifra(rs[n_rs].str, enc, key);
        else if(choose == 'D') decifra(rs[n_rs].str, enc, key);
        else printf("\nDISASTRO\n");

        printf("%s", enc);
        strcpy(rs[n_rs].str, enc);
        n_rs++;
    }
    fclose(fptr);

    choose = getchar();
    while(getchar() != '\n');

    if(choose == 's'){
        // FILENAME
        scanf("%s", fileName);

        FILE *fptr2 = fopen(fileName, "w");
        if(fptr2 == NULL){
            printf("Errore scrittura file: %s!\n", fileName);
            return -1;
        }

        for(int i = 0; i < n_rs; i++){
            fprintf(fptr2, "%s", rs[i].str);
        }
        fclose(fptr2);
    }

    return 0;
}