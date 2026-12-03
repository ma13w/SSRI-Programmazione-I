/* Esempio SBAGLIATO: l'algoritmo e' giusto, ma stampa messaggi in piu'.
 * Provate:  python3 verifica.py esempi/es2_con_messaggi.c */
#include <stdio.h>

int palindromo(int n) {
    int originale = n, rovesciato = 0;
    while (n > 0) {
        rovesciato = rovesciato * 10 + n % 10;
        n = n / 10;
    }
    return originale == rovesciato;
}

int main(void) {
    int n;
    printf("Inserisci un numero: ");
    scanf("%d", &n);
    if (palindromo(n))
        printf("Il numero %d e' palindromo: 1\n", n);
    else
        printf("Il numero %d non e' palindromo: 0\n", n);
    return 0;
}
