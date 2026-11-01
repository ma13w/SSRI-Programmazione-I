// ma13w - zero AI

#include <stdio.h>
#include <limits.h>

int main(){
    int A, B;

    A = 25;
    B = 15;

    int resto, temp_a = A, temp_b = B;
    while(temp_b != 0){
        resto = temp_a % temp_b;
        temp_a = temp_b;
        temp_b = resto;
    }
    printf("MCD = %d\n", temp_a);

    int found = 0, x, y;
    x = y = INT_MIN+1;
    while(found < 5){
        if(x == INT_MAX){
            x = INT_MIN+1;
            y++;
        }

        if(A*x + B*y == temp_a){
            printf("x: %d \ny: %d\n\n", x, y);
            found++;

            x = INT_MIN+1;
            y++;
        }

        x++;
    }

    return 0;
}