#include <stdio.h>

int read_int(char msg[]);
int sum(int a, int b);

int main(){
    int num1, num2;

    do{
        num1 = read_int("Inserisci un numero: ");
    }while(num1 <= 0);

    do{
        num2 = read_int("Inserisci un numero: ");
    }while(num1 <= 0);

    printf("La somma di: %d + %d = %d\n\n", num1, num2, sum(num1, num2));
    return 0;
}

int read_int(char msg[]){
    int n;
    printf("%s", msg);
    scanf("%d", &n);

    return n;
}

int sum(int a, int b){
    return a+b;
}
