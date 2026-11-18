#include <stdio.h>
#include <stdlib.h>

void applica(const int *arr, const size_t dim_arr, int *result, int (*fun)(const int *, const size_t));
int somma(const int *arr, const size_t dim_arr);
int moltipicazione(const int *arr, const size_t dim_arr);

void applica_iterativo(int *arr, const size_t dim_arr, void (*fun)(int *));
void next(int *elem);
void low(int *elem);

int main(void){
    int arr[] = {1, 2, 3, 4, 5, 6};
    size_t dim = sizeof(arr) / sizeof(int);
    int result;

    applica(arr, dim, &result, somma);
    printf("SOMMA: %d\n\n", result);

    applica(arr, dim, &result, moltipicazione);
    printf("MULT: %d\n\n", result);

    printf("----- +1 -----\n");
    applica_iterativo(arr, dim, next);
    for(size_t i = 0; i < dim; i++){
        printf("%zu) %d\n", i, arr[i]);
    }

    printf("\n----- -1 -----\n");
    applica_iterativo(arr, dim, low);
    for(size_t i = 0; i < dim; i++){
        printf("%zu) %d\n", i, arr[i]);
    }

    return 0;
}

int somma(const int *arr, const size_t dim_arr){
    int sum = 0;
    for(size_t i = 0; i < dim_arr; i++) sum += arr[i];
    return sum;
}

int moltipicazione(const int *arr, const size_t dim_arr){
    int mul = 1;
    for(size_t i = 0; i < dim_arr; i++) mul *= arr[i];
    return mul;
}

void applica(const int *arr, const size_t dim_arr, int *result, int (*fun)(const int *, const size_t)){
    *result = fun(arr, dim_arr);
}

void applica_iterativo(int *arr, const size_t dim_arr, void (*fun)(int *)){
    for(size_t i = 0; i < dim_arr; i++){
        fun(&arr[i]);
    }
}
void next(int *elem){
    // *elem += 1;
    (*elem)++;
}
void low(int *elem){
    (*elem)--;
}