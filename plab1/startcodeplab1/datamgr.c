#define _GNU_SOURCE

#include "lib/dplist.h"

#include <stdlib.h>
#include <stdio.h>
#include <inttypes.h>

#include "datamgr.h"

typedef struct {
    sensor_id_t sensor_id;
    room_id_t room_id;
    sensor_value_t running_avg;
    sensor_ts_t last_modified;
    int value_index;
    int value_count;
    sensor_value_t values[RUN_AVG_LENGTH];
} my_element_t;

static dplist_t *sensor_list = NULL;

void* element_copy(void * element);
void element_free(void ** element);
int element_compare(void * x, void * y);

void * element_copy(void * element) {
    my_element_t* copy = malloc(sizeof (my_element_t));
    copy->sensor_id = ((my_element_t*)element)->sensor_id;
    copy->room_id = ((my_element_t*)element)->room_id;
    copy->running_avg = ((my_element_t*)element)->running_avg;
    copy->last_modified = ((my_element_t*)element)->last_modified;
    copy->value_count = ((my_element_t*)element)->last_modified;
    copy->value_index = ((my_element_t*)element)->last_modified;
    for(int i = 0; i < RUN_AVG_LENGTH; i++){
        copy->values[i] = ((my_element_t*)element)->values[i];
    }
    return (void *) copy;
}

void element_free(void ** element) {
    free(*element);
    *element = NULL;
}

int element_compare(void * x, void * y) {
    return ((((my_element_t*)x)->sensor_id < ((my_element_t*)y)->sensor_id) ? -1 : (((my_element_t*)x)->sensor_id == ((my_element_t*)y)->sensor_id) ? 0 : 1);
}

void ck_assert_msg(bool result, char * msg){
    if(!result) printf("%s\n", msg);
}

void datamgr_parse_sensor_files(FILE *fp_sensor_map, FILE *fp_sensor_data){
    if(fp_sensor_map == NULL || fp_sensor_data == NULL) return;

    sensor_list = dpl_create(element_copy, element_free, element_compare);

    sensor_id_t sensor_id;
    room_id_t room_id;

    my_element_t *sensor = (my_element_t *)malloc(sizeof(my_element_t));
    while(fscanf(fp_sensor_map, "%" SCNu16 " %" SCNu16, &room_id, &sensor_id) == 2){
        sensor->sensor_id = sensor_id;
        sensor->room_id = room_id;
        sensor->running_avg = 0;
        sensor->last_modified = 0;
        sensor->value_index = 0;
        sensor->value_count = 0;

        sensor_list = dpl_insert_at_index(sensor_list, sensor, dpl_size(sensor_list), true);
    }
    free(sensor);

    sensor_data_t sensor_data;
    my_element_t *tmp = (my_element_t *)malloc(sizeof(my_element_t));
    while (fread(&sensor_data.id, sizeof(sensor_data.id), 1, fp_sensor_data) == 1 && fread(&sensor_data.value, sizeof(sensor_data.value), 1, fp_sensor_data) == 1 && fread(&sensor_data.ts, sizeof(sensor_data.ts), 1, fp_sensor_data) == 1){
        tmp->sensor_id = sensor_data.id;
        int sensor_index = dpl_get_index_of_element(sensor_list, tmp);
        my_element_t *ref = dpl_get_element_at_index(sensor_list, sensor_index);
        ref->last_modified = sensor_data.ts;

        ref->value_index %= RUN_AVG_LENGTH;
        ref->values[ref->value_index] = sensor_data.value;
        ref->value_index++;
        ref->value_count++;

        sensor_value_t sum = 0;
        if(ref->value_count >= RUN_AVG_LENGTH){
            for(int i = 0; i < RUN_AVG_LENGTH; i++){
                sum += ref->values[i];
            }
            sum /= RUN_AVG_LENGTH;
        }
        ref->running_avg = sum;
    }
    free(tmp);

    // LOG MESSAGES??
    // INVALID IDS HANDLER

}

void datamgr_free(){
    dpl_free(&sensor_list, true);
    sensor_list == NULL;
}

uint16_t datamgr_get_room_id(sensor_id_t sensor_id){
    my_element_t *tmp = (my_element_t *)malloc(sizeof(my_element_t));
    tmp->sensor_id = sensor_id;
    int sensor_index = dpl_get_index_of_element(sensor_list, tmp);
    my_element_t *ref = dpl_get_element_at_index(sensor_list, sensor_index);
    free(tmp);

    return ref->room_id;
}

sensor_value_t datamgr_get_avg(sensor_id_t sensor_id){
    my_element_t *tmp = (my_element_t *)malloc(sizeof(my_element_t));
    tmp->sensor_id = sensor_id;
    int sensor_index = dpl_get_index_of_element(sensor_list, tmp);
    my_element_t *ref = dpl_get_element_at_index(sensor_list, sensor_index);
    free(tmp);

    return ref->running_avg;
}

time_t datamgr_get_last_modified(sensor_id_t sensor_id){
    my_element_t *tmp = (my_element_t *)malloc(sizeof(my_element_t));
    tmp->sensor_id = sensor_id;
    int sensor_index = dpl_get_index_of_element(sensor_list, tmp);
    my_element_t *ref = dpl_get_element_at_index(sensor_list, sensor_index);
    free(tmp);

    return ref->last_modified;
}

int datamgr_get_total_sensors(){
    return dpl_size(sensor_list);
}