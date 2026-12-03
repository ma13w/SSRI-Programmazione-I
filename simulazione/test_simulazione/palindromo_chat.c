#include <stdio.h>

int cifre(int n){
    int c = 0;
    while(n != 0){
        n /= 10;
        c++;
    }
    return c;
}

int revert(int n, int acc){
    if (n == 0) return acc;
    return revert(n / 10, acc * 10 + n % 10);
}

int palindromo(int num){
    return num == revert(num, 0);
}

int main(){
    int num;
    scanf("%d", &num);
    // printf("revert(%d) = %d\n", num, palindromo(num));
    printf("%d\n", palindromo(num));

    return 0;
}