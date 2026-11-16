#include <stdio.h>

int read_int(char msg[]);
int fibonacci(int n);

int main(){
    int numero, f;

    numero = read_int("Inserisci un numero per la serie di Fibonacci: ");
    f = fibonacci(numero);

    if(f == -1) printf("Errore, numero non valido!\n");
    else printf("Fibonacci(%d) = %d\n", numero, f);

    return 0;
}

int read_int(char msg[]){
    int n;
    printf("%s", msg);
    scanf("%d", &n);

    return n;
}

int fibonacci(int n){
    if(n < 1) return -1;
    if(n > 2) return fibonacci(n-1) + fibonacci(n-2);
    else return 1;
}