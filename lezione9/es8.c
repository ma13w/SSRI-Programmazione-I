#include <stdio.h>
#include <string.h>

#define DIM 5

void ordina(char **s, int lung);

int main(){
    char strings[DIM][BUFSIZ];
    char *pntrs[DIM];
    char buffer[BUFSIZ];

    for(int i = 0; i < DIM; i++){
        printf("Inserisci una stringa: ");
        if(fgets(buffer, BUFSIZ, stdin) == NULL){
            printf("Errore di lettura!\n");
            return -1;
        }
        buffer[strcspn(buffer, "\n")] = '\0';

        strcpy(strings[i], buffer);
        pntrs[i] = strings[i];
    }

    // for(int i = 0; i < DIM; i++){
    //     printf("Stringa: %s\n", *(pntrs + i));
    // }

    ordina(pntrs, DIM);

    for(int i = 0; i < DIM; i++){
        printf("Stringa: %s\n", *(pntrs + i));
    }

    printf("\n\n");
    return 0;
}

void ordina(char **s, int lung){
    for(int j = 0; j < lung-1; j++){
        for(int i = 0; i < lung-j-1; i++){
            printf("\nS1: %s\n", *(s+i));
            printf("S2: %s\n\n", *(s+i+1));
            if(strlen(*(s+i)) > strlen(*(s+i+1))){
                char *temp;
                temp = *(s+i);
                *(s+i) = *(s+1+i);
                *(s+1+i) = temp;
            }
            printf("\nS1: %s\n", *(s+i));
            printf("S2: %s\n\n", *(s+i+1));
        }
    }
}