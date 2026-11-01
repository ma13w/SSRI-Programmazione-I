#include <stdio.h>
#include <stdlib.h>



int main(){
    int integer_number;
    char extra;
    printf("Inserisci un numero intero: ");
    
    if(scanf("%d%c", &integer_number, &extra) != 1 && extra != '\n'){
        printf("Errore: devi inserire un numero intero.\n");
        return 1;
    }

    printf("Intero: %d\n\n", integer_number);

    double float_number;
    printf("Inserisci un numero float: ");
    if(scanf("%lf%c", &float_number) != 1){
        printf("Errore: devi inserire un numero decimale.\n");
        return 1;
    }
    printf("%g\n\n", float_number);

    return 0;
}