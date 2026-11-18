#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct studente {
    char nome[BUFSIZ];
    char cognome[BUFSIZ];
    int matricola;
    double voti[BUFSIZ];
    size_t dim_voti;

    double (*ptr_media)(const double *, const size_t);n
};

double media_voti(const double *arr, const size_t dim){
    double sum = 0.0;
    for(size_t i = 0; i < dim; i++){
        sum += arr[i];
        printf("debug: %g\n", arr[i]);
    }
    return sum/dim;
}

int main(){
    struct studente studenti[100];

    strcpy(studenti[0].nome, "Mario");
    strcpy(studenti[0].cognome, "Rossi");
    studenti[0].matricola = 129381;

    studenti[0].voti[0] = 1.0;
    studenti[0].voti[1] = 2.0;
    studenti[0].voti[2] = 3.0;

    studenti[0].dim_voti = 3;
    studenti[0].ptr_media = media_voti;

    for(size_t i = 0; i < studenti[0].dim_voti; i++){
        printf("main: %g\n", studenti[0].voti[i]);
    }

    printf("Media %.2lf di %s\n\n", voti_media(studenti[0].voti, studenti[0].dim_voti), studenti[0].nome);

}