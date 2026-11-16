#include <stdio.h>
#include <math.h>

void input(double *var, char msg[]);
double discriminante(double a, double b, double c);
void result(double a, double b, double delta);

int main(){
    double a, b, c, delta;

    input(&a, "Inserisci il coefficente a: ");
    input(&b, "Inserisci il coefficente b: ");
    input(&c, "Inserisci il coefficente c: ");

    delta = discriminante(a, b, c);
    delta >= 0 ? result(a, b, delta) : printf("Non ci sono radici reali");

    printf("\n\n");
    return 0;
}


void input(double *var, char msg[]){
    printf("%s", msg);
    scanf("%lf", var);
}

double discriminante(double a, double b, double c){
    return (b*b)-(4*a*c);
}

void result(double a, double b, double delta){
    if(delta == 0) printf("Soluzione: %lf\n", (-b+sqrt(delta))/(2*a));
    else{
        printf("\n\nSoluzione: %.2f\n", (-b+sqrt(delta))/(2*a));
        printf("Soluzione: %.2f", (-b-sqrt(delta))/(2*a));
    }
}
