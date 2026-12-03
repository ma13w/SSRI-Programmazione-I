/*
 * Esercizio di prova: palindromo.
 *
 * Un numero intero e' palindromo se le sue cifre lette da sinistra a destra e da destra
 * a sinistra sono uguali (12321 e 4444 lo sono, 41412 no).
 *
 * Scrivete la funzione palindromo, che riceve un intero non negativo (al piu' 9 cifre)
 * e restituisce 1 se e' palindromo, 0 altrimenti. Non usate funzioni di libreria per
 * convertire l'intero in stringa.
 *
 * Formato di input e output (vincolante):
 *   - il main legge dallo standard input UN numero intero;
 *   - stampa sullo standard output SOLO 1 oppure 0, seguito da un a capo;
 *   - nessun altro messaggio (niente "Inserisci un numero:").
 *
 * Provate con:   python3 verifica.py es2.c
 */
#include <stdio.h>

int palindromo(int n) {
    /* TODO: scrivete qui la soluzione */
    return 0;
}

int main(void) {
    int n;
    scanf("%d", &n);
    printf("%d\n", palindromo(n));
    return 0;
}
