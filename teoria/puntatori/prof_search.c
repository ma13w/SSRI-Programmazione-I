#include <stdio.h>
#include <stdbool.h>
bool compare(const void *a, const void *b)
{ return *(const int *)a == *(const int *)b; }
int search(void *arr, int arr_size, int ele_size, void *x,
bool (*compare)(const void *, const void *))
{
char *ptr = (char *)arr; /* char *: avanza di un byte */
int i;
for (i = 0; i < arr_size; i++)
if (compare(ptr + i * ele_size, x))
return i;
return -1;
}
int main(void)
{
int arr[] = {2, 5, 7, 90, 70}, x = 90;
int n = sizeof(arr) / sizeof(arr[0]);
printf("Indice %d\n", search(arr, n, sizeof(int), &x, compare));
return 0;
}