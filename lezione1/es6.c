#include <stdio.h>
#include <stdlib.h>
#include <limits.h>


int main(){
    int num = INT_MAX;
    printf("INT_MAX +1 = %d\n", num+1); // INT_MAX +1, torna al minimo, controllo infatti che è uguale a INT_MIN
    printf("INT_MIN = %d\n", INT_MIN);

    return 0;
}