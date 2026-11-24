#include <stdio.h>
#include <stdlib.h>

int D(int m, int n){
    if(n == 0 || m == 0) return 1;
    return D(m - 1, n) + D(m, n - 1) + D(m - 1, n - 1);
}

int main(){
    int m = 3, n = 3;
    printf("Delannoy: %d\n", D(m,n));
    return 0;
}