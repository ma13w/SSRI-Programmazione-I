#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <float.h>

int main(){
    printf("Minimo int: %d\n", INT_MIN);
    printf("Massimo int: %d\n\n", INT_MAX);

    printf("Minimo char: %d\n", CHAR_MIN);
    printf("Massimo char: %d\n\n", CHAR_MAX);

    printf("Minimo float: %g\n", FLT_MIN);
    printf("Massimo float: %g\n\n", FLT_MAX);

    printf("Minimo double: %g\n", DBL_MIN);
    printf("Massimo double: %g\n", DBL_MAX);

    return 0;
}