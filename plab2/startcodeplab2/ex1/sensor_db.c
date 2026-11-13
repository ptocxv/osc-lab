#include "config.h"
#include "sensor_db.h"

FILE * open_db(char * filename, bool append){
    if(filename == NULL) return NULL;

    if(append == true) return fopen(filename, "a"); //append - open at the end of the file
    else return fopen(filename, "w"); //overwrite - open at the start of the file (swipe all content)
}

int insert_sensor(FILE * f, sensor_id_t id, sensor_value_t value, sensor_ts_t ts){
    if(f == NULL) return -1;
    return fprintf(f, "%u,%f,%ld\n", (unsigned)id, value, (long)ts);
}

int close_db(FILE * f){
    if(f == NULL) return -1;
    return fclose(f);
}