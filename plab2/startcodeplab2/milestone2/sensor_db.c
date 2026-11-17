#include "config.h"
#include "sensor_db.h"
#include "logger.h"

FILE * open_db(char * filename, bool append){
    if(filename == NULL){
        create_log_process();
        write_to_log_process("An error occurred when writing to the csv file.");
        return NULL;
    }

    if(append == true){
        FILE *res = fopen(filename, "a"); //append - open at the end of the file 
        create_log_process();
        write_to_log_process("A new csv file is created or an existing file has been opened.");
        return res;
    }
    else{
        FILE *res = fopen(filename, "w"); //overwrite - open at the start of the file (swipe all content) 
        create_log_process();
        write_to_log_process("A new csv file is created or an existing file has been opened.");
        return res;
    }
}

int insert_sensor(FILE * f, sensor_id_t id, sensor_value_t value, sensor_ts_t ts){
    if(f == NULL){
        write_to_log_process("An error occurred when writing to the csv file.");
        return -1;
    }
    int res = fprintf(f, "%u,%f,%ld\n", (unsigned)id, value, (long)ts);
    write_to_log_process("Data insertion succeeded.");
    return res;
}

int close_db(FILE * f){
    if(f == NULL){
        write_to_log_process("An error occurred when writing to the csv file.");
        return -1;
    }
    int res = fclose(f);
    write_to_log_process("The csv file has been closed.");
    end_log_process();
    return res;
}