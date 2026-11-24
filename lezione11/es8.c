#include <stdio.h>
#include <stdlib.h>

int F(int n);
int M(int n);

int main(){
    printf("n\tF(n)\tM(n)\n");
    for(int i = 0; i <= 4; i++){
        printf("%d\t%d\t%d\n", i, F(i), M(i));
    }

    return 0;
}

int F(int n){
    if(n == 0) return 1;
    return n -  M(F(n - 1));   
}
int M(int n){
    if(n == 0) return 0;
    return n - F(M(n - 1));
}