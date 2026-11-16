#include <stdio.h>

int read_int(char msg[]);
int fattoriale(int n);
int cifre(int n);

int main(){
    int n, f;

    do{
        n = read_int("Inserisci un numero positivo: ");
    }while(n <= 0);

    f = fattoriale(n);
    printf("Fattoriale(%d) = %d\n", n, f);
    printf("Numero cifre: %d\n", cifre(f));

    return 0;
}

int read_int(char msg[]){
    int n;
    printf("%s", msg);
    scanf("%d", &n);

    return n;
}

int fattoriale(int n){
    // int f = 1;
    // for(; n > 0; n--) f *= n;
    // return f;

    if(n > 1) return n * fattoriale(n-1);
    return 1;
}

int cifre(int n){
    int counter = 0;
    if(n < 0) n = -n; // anche se impossibile con fibonacci

    while(n != 0){
        n /= 10;
        counter++;
    }

    return counter;
}