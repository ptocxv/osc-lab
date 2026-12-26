#include "sensor_db.h"
#include "pthread.h"
#include "sbuffer.h"

#define BUFFER_SIZE 256

FILE * open_db(char * filename, bool append){

    if(filename == NULL){
        //create_log_process();
        write_to_log_process("An error occurred when opening the csv file.");
        return NULL;
    }

    if(append == true){
        FILE *res = fopen(filename, "a"); //append - open at the end of the file 
        //create_log_process();
        if(res == NULL) write_to_log_process("An error occurred when opening the csv file.");
        else write_to_log_process("A new data.csv file has been created.");
        return res;
    }
    else{
        FILE *res = fopen(filename, "w"); //overwrite - open at the start of the file (swipe all content) 
        if(res == NULL) write_to_log_process("An error occurred when opening the csv file.");
        else write_to_log_process("A new data.csv file has been created.");
        return res;
    }
}

int insert_sensor(FILE * f, sensor_id_t id, sensor_value_t value, sensor_ts_t ts){
    if(f == NULL){
        write_to_log_process("An error occurred when writing to the csv file.");
        return -1;
    }
    int res = fprintf(f, "%u,%f,%ld\n", (unsigned)id, value, (long)ts);
    if(res < 0 || fflush(f) != 0){
        write_to_log_process("An error occurred when writing to the csv file.");
        return -1;
    }
    
    char msg[BUFFER_SIZE];
    snprintf(msg, sizeof(msg), "Data insertion from sensor %u succeeded.", (unsigned)id);
    write_to_log_process(msg);
    return res;
}

int close_db(FILE * f){
    if(f == NULL){
        write_to_log_process("An error occurred when closing the csv file.");
        return -1;
    }
    int res = fclose(f);
    if(res != 0){
        write_to_log_process("An error occurred when closing the csv file.");
    }
    else{
        write_to_log_process("The data.csv file has been closed.");
    }
    return res;
}

void *storagemgr_thread(void *arg){
    sbuffer_t *buffer = (sbuffer_t *) arg;
    sensor_data_t data;

    FILE *f = open_db("data.csv", false);

    while(sbuffer_read(buffer, &data, storagemgr) == SBUFFER_SUCCESS){
        insert_sensor(f, data.id, data.value, data.ts);
        sbuffer_remove(buffer);
    }

    close_db(f);

    pthread_exit(NULL);

    return 0;
}