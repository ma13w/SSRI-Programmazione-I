#include <stdio.h>

int potenza(int num, int e){
    int result = 1;
    for(; e > 0; e--) result *= num;

    return result;
}

int main(){
    for(int i = 1; i <= 10; i++) printf("%d-", potenza(i, 2));
    printf("\n\n");
    for(int i = 1; i <= 10; i++) printf("%d-", potenza(i, 3));

    return 0;
}