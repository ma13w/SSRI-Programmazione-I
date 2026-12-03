#include <stdio.h>

int cifre(int n){
    int c = 0;
    while(n != 0){
        n /= 10;
        c++;
    }
    return c;
}

int revert(int num, int len_num, int div){
    int cifra, newNum = 0, mult = 1;

    for(int i = 0; i < len_num; i++){
        // cifra = ((num - (num % div)) / div) % 10;
        cifra = (num / div) % 10;
        div /= 10;

        newNum += cifra * mult;
        mult *= 10;
    }

    return newNum;
}

int palindromo(int num){
    int len_num = cifre(num);
    int div = 1;
    for(int i = 0; i < len_num-1; i++) div *= 10;

    int num_revert = revert(num, len_num, div);
    
    return num == num_revert;
}

int main(){
    int num;
    scanf("%d", &num);
    // printf("revert(%d) = %d\n", num, palindromo(num));
    printf("%d\n", palindromo(num));
}