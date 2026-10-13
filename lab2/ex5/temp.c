#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define freq 1
#define minval -10
#define maxval 35

int main(){

    srand(time(NULL));

    double temp = minval + (rand() / RAND_MAX) * (maxval - minval);

    printf("Temperature = %d%1.2f", temp, localtime())

}