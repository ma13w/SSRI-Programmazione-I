#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct ArrayParole{
    char *words[100];
    int counter;
};

int inserisci(struct ArrayParole *arr, char *s, int str_len){ // se non vuole str_len, allora non usare strcpy ma for fino a \0
    if(arr->counter >= 100) return -1;

    char *str_ptr = (char *)malloc((str_len+1) * sizeof(char));
    if(str_ptr == NULL) return -1;

    // printf("\tDinserisci: %s - %d\n", s, str_len);

    strcpy(str_ptr, s);
    arr->words[arr->counter] = str_ptr;
    arr->counter += 1;

    return arr->counter;
}

void rimuovi(struct ArrayParole *arr){
    if(arr->counter == 0) return;
    arr->counter--;
    free(arr->words[arr->counter]);
}

int unisci(struct ArrayParole *arr1, struct ArrayParole *arr2, struct ArrayParole *newArr){ // posso ritornare newArr non per forza passarlo come parametro, mettendo come tipo di ritorno "void*"
    if(arr1->counter + arr2->counter > 100) return -1;

    newArr->counter = 0;

    for(int i = 0; i < arr1->counter; i++) {
        if(inserisci(newArr, arr1->words[i], strlen(arr1->words[i])) == -1){
            return -1;
            cancella(newArr);
        }
    }
    for(int i = 0; i < arr2->counter; i++) {
        if(inserisci(newArr, arr2->words[i], strlen(arr2->words[i])) == -1){
            return -1;
            cancella(newArr);
        }
    }


    return newArr->counter;
}

void cancella(struct ArrayParole *arr){
    for(int i = 0; i < arr->counter; i++){
        free(arr->words[i]);
    }
    arr->counter = 0;
}

void ribalta(struct ArrayParole *arr){
    char *temp;
    int j = arr->counter-1;

    for(int i = 0; i < arr->counter/2; i++){
        // printf("\t> i: %p\t> j: %p\n", (void*)arr->words[i], (void*)arr->words[j]);
        temp = arr->words[i];
        arr->words[i] = arr->words[j];
        arr->words[j] = temp;
        j--;
    }
}

int main(){
    struct ArrayParole array;
    array.counter = 0;
    inserisci(&array, "Lezione", 7);
    inserisci(&array, "di", 2);
    inserisci(&array, "Programazione", 13);
    for(int i = 0; i < array.counter; i++) printf("%s\n", array.words[i]);
    printf("------\n\n");

    struct ArrayParole vettore;
    vettore.counter = 0;
    inserisci(&vettore, "in", 2);
    inserisci(&vettore, "Via", 3);
    inserisci(&vettore, "Celoira", 7);
    for(int i = 0; i < vettore.counter; i++) printf("%s\n", vettore.words[i]);
    printf("------\n\n");

    struct ArrayParole newArr;
    if(unisci(&array, &vettore, &newArr) == -1) printf("Errore!\n");
    for(int i = 0; i < newArr.counter; i++) printf("%s\n", newArr.words[i]);
    printf("------\n\n");

    ribalta(&newArr);
    for(int i = 0; i < newArr.counter; i++) printf("%s\n", newArr.words[i]);


    cancella(&array);
    cancella(&vettore);
    cancella(&newArr);
    return 0;
}