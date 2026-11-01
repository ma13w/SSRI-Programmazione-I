#include <stdio.h>


/********************************************************
* Calcola il m.c.d di due interi a, b > 0 applicando *
* l'algoritmo delle sottrazioni successive di Euclide. *
********************************************************/
int main(void){
    int a=130, b=3; //Deve essere a,b > 0

    printf("Il m.c.d. di %d e %d e': ",a,b);

    while (a != b)
    {
        if (a > b) a=a-b;
        else b=b-a;
    }

    printf("MCD: %d\n",a);
    return 0;
}