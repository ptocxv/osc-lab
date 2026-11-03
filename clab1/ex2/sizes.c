#include<stdio.h>

int main() {

    printf("\n Size of int: %ld", sizeof(int));
    printf("\n Size of char: %ld", sizeof(char));
    printf("\n Size of float: %ld", sizeof(float));
    printf("\n Size of double: %ld", sizeof(double));
    printf("\n Size of void: %ld", sizeof(void));

    char *p;
    printf("\n Size of pointer: %ld", sizeof(p));
    printf("\n Size of pointer value: %ld", sizeof(*p));
    printf("\n Size of pointer address: %ld\n", sizeof(&p));

}