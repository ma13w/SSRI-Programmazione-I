/* Esempio SBAGLIATO: rispetta il formato, ma l'algoritmo confronta solo la prima e
 * l'ultima cifra. Passa alcuni test e non altri: quale? perche'?
 * Provate:  python3 verifica.py esempi/es2_prima_ultima.c */
#include <stdio.h>

int palindromo(int n) {
    int ultima = n % 10;
    int prima = n;
    while (prima > 9)
        prima = prima / 10;
    return prima == ultima;
}

int main(void) {
    int n;
    scanf("%d", &n);
    printf("%d\n", palindromo(n));
    return 0;
}
