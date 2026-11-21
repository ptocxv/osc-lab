#include "config.h"
#include "sensor_db.h"
#include "logger.h"

FILE * open_db(char * filename, bool append){

    if(create_log_process() != 0) return NULL;

    if(filename == NULL){
        //create_log_process();
        write_to_log_process("An error occurred when opening the csv file.");
        return NULL;
    }

    if(append == true){
        FILE *res = fopen(filename, "a"); //append - open at the end of the file 
        //create_log_process();
        if(res == NULL) write_to_log_process("An error occurred when opening the csv file.");
        else write_to_log_process("A new csv file is created or an existing file has been opened.");
        return res;
    }
    else{
        FILE *res = fopen(filename, "w"); //overwrite - open at the start of the file (swipe all content) 
        if(res == NULL) write_to_log_process("An error occurred when opening the csv file.");
        else write_to_log_process("A new csv file is created or an existing file has been opened.");
        return res;
    }
}

int insert_sensor(FILE * f, sensor_id_t id, sensor_value_t value, sensor_ts_t ts){
    if(f == NULL){
        write_to_log_process("An error occurred when writing to the csv file.");
        return -1;
    }
    int res = fprintf(f, "%u,%f,%ld\n", (unsigned)id, value, (long)ts);
    if(res < 0) write_to_log_process("An error occurred when writing to the csv file.");
    else write_to_log_process("Data insertion succeeded.");
    return res;
}

int close_db(FILE * f){
    if(f == NULL){
        write_to_log_process("An error occurred when closing the csv file.");
        end_log_process();
        return -1;
    }
    int res = fclose(f);
    if(res != 0){
        write_to_log_process("An error occurred when closing the csv file.");
        end_log_process();
    }
    else{
        write_to_log_process("The csv file has been closed.");
        end_log_process();
    }
    return res;
}