#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <stdbool.h>
#include <time.h>

#include <pthread.h>

#include "sbuffer.h"

pthread_mutex_t fMutex; // file mutex, guarantee only 1 rthread writes to the file at a time

void *wthread(void *arg){
    sbuffer_t *buffer = (sbuffer_t*) arg;
    sensor_data_t sensor_data;
    FILE * fp_sensor_data = fopen("sensor_data", "rb");

    if(fp_sensor_data == NULL) pthread_exit(NULL);

    while(fread(&sensor_data.id, sizeof(sensor_data.id), 1, fp_sensor_data) == 1 && fread(&sensor_data.value, sizeof(sensor_data.value), 1, fp_sensor_data) == 1 && fread(&sensor_data.ts, sizeof(sensor_data.ts), 1, fp_sensor_data) == 1){
        sbuffer_insert(buffer, &sensor_data);

        usleep(10000);
    }

    sensor_data_t eos_data = {.id = 0, .value = 0.0, .ts = 0};
    sbuffer_insert(buffer, &eos_data);

    fclose(fp_sensor_data);
    pthread_exit(NULL);
}

void *rthread(void *arg){
    sbuffer_t *buffer = (sbuffer_t*) arg;
    sensor_data_t sensor_data;

    while(1){
        if(sbuffer_remove(buffer, &sensor_data) == SBUFFER_NO_DATA) break; // EOS detected, terminate
        
        if(sbuffer_remove(buffer, &sensor_data) == SBUFFER_SUCCESS){

            pthread_mutex_lock(&fMutex);

            FILE * fp_sensor_db = fopen("sensor_data_out.csv", "a");
            fprintf(fp_sensor_db, "%u %f %ld\n", (unsigned)sensor_data.id, sensor_data.value, (long)sensor_data.ts);
            fclose(fp_sensor_db);

            pthread_mutex_unlock(&fMutex);

            usleep(25000);
        }
    }
    pthread_exit(NULL);
}

int main(){

    sbuffer_t *buffer = NULL;
    pthread_t wthrd;
    pthread_t rthrd1;
    pthread_t rthrd2;

    sbuffer_init(&buffer);
    FILE * fp_sensor_db = fopen("sensor_data_out.csv", "w");

    pthread_mutex_init(&fMutex, NULL);
    
    pthread_create(&wthrd, NULL, wthread, buffer);
    pthread_create(&rthrd1, NULL, rthread, buffer);
    pthread_create(&rthrd2, NULL, rthread, buffer);

    pthread_join(wthrd, NULL);
    pthread_join(rthrd1, NULL);
    pthread_join(rthrd2, NULL);

    pthread_mutex_destroy(&fMutex);

    sbuffer_free(&buffer);
    fclose(fp_sensor_db);
    return EXIT_SUCCESS;

}
