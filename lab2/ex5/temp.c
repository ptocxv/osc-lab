#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define freq 1
#define minval -10
#define maxval 35

int main(){

    //time(NULL) -> how many seconds after 1/1/1970
    //

    srand(time(NULL));
    //
    

    while(1){
        double temp = minval + ((double)rand() / RAND_MAX) * (maxval - minval);
    
        time_t t_curr = time(NULL);
        struct tm *t_local = localtime(&t_curr); // localtime turns large seconds into calendar format; take a pointer, return a pointer
        
        printf("Temperature = %1.2f %s", temp, asctime(t_local)); // take a pointer, return a string
        fflush(stdout);

        sleep(freq);
    }
    

}