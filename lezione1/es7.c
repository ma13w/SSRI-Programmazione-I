#include <stdio.h>
#include <stdlib.h>
#include <float.h>


int main(){
    float num = FLT_MIN;
    printf("%g\n", num);
    
    num = num/FLT_MAX;
    printf("%g\n", num);

    return 0;
}