#include <stdio.h>

int main(){
    short n, pow = 1, tot = 0, find = -1;

    do{
        printf("Numero: ");
        scanf("%hd", &n);

        if(n != 1) for(int i = 0; i < n; i++) pow = pow*2;
        tot += pow;

        if(tot != 0 && find != -1){
            for(int i = 0; i < 9; i++){
                if(i*i == tot) find = 1;
            }

            for(int j = 1; j <= 9; j++){
                if((tot-j)==n*n){
                    find = 1;
                    break;
                }
                printf("FOR tot: %hd\n", tot);
                printf("FOR j: %hd\n", j);
            }
        }

        if(find == 1){
            printf("eiste!\n");
            tot -= pow;
            printf("tot: %hd\n\n", tot);
        }else{
            printf("tot: %hd\n\n", tot);
        }

        find = 0;
        pow = 1;
    }while(n != 0);

    return 0;
}




/*


1   0001
2   0010
3   0011
4   0100
5   0101
6   0110
7   0111
8   1000
9   1001

000000001
000000010

1
2
4
8
16
32
64
128
256


*/