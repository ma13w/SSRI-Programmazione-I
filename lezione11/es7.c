#include <stdio.h>
#include <stdlib.h>

int fatt(int n);
int binom(int n, int k);
int bell(int n);

int main(){
    printf("Bell: %d\n", bell(1));
    return 0;
}

int fatt(int n){
    if(n < 0) return -1;
    if(n == 0 | n == 1) return 1;
    return n * fatt(n-1);
}

int binom(int n, int k){
    if(k > n) return -1;
    if(n < 1) return -2;
    return fatt(n)/(fatt(k)*fatt(n-k));
}

int bell(int n){
    int s=0; 

    if(n < 0) return -1;
    if(n == 0 || n == 1) return 1;

    for(int k = 0; k < n; k++) s += binom(n-1, k) * bell(k);

    return s;
}