#include <stdio.h>

int main(){
    int v1, v2, goal;

    v1 = 3; // MAX 100
    v2 = 4; // MAX 100
    goal = 2;

    int visited[101][101];


    // R(x) rimpie il contenitore
    // S(x) svuota il contenitore
    // C(x,y) travasa fino al colmo
    // T(x,y) travasa completamente

    return 0;
}


/*

riempi il secchio 1 → (A, b)
riempi il secchio 2 → (a, B)
svuota il secchio 1 → (0, b)
svuota il secchio 2 → (a, 0)
versa 1 in 2 → il travaso è min(a, B−b)
versa 2 in 1 → il travaso è min(b, A−a)

*/