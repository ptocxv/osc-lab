#include <stdio.h>
#include <stdlib.h>
#include <inttypes.h>
#include "config.h"
#include "lib/tcpsock.h"

#include <pthread.h>

#include "connmgr.h"
#include <stdbool.h>

#define BUFFER_SIZE 256

sbuffer_t *buffer;

void *worker(void *arg){
    tcpsock_t *client = (tcpsock_t *) arg;

    sensor_data_t data;
    sensor_id_t sensor_id;
    int bytes, result;

    bool opened = false;
    char msg[BUFFER_SIZE];

    if(tcp_set_timeout(client, TIMEOUT) != TCP_NO_ERROR) exit(EXIT_FAILURE);

    do {
        // read sensor ID
        bytes = sizeof(data.id);
        result = tcp_receive(client, (void *) &data.id, &bytes);
        if(result != TCP_NO_ERROR || bytes < sizeof(data.id)) break;
        // read temperature
        bytes = sizeof(data.value);
        result = tcp_receive(client, (void *) &data.value, &bytes);
        if(result != TCP_NO_ERROR || bytes < sizeof(data.value)) break;
        // read timestamp
        bytes = sizeof(data.ts);
        result = tcp_receive(client, (void *) &data.ts, &bytes);
        if(result != TCP_NO_ERROR || bytes < sizeof(data.ts)) break;

        if(!opened){
            opened = true;
            sensor_id = data.id;
            snprintf(msg, sizeof(msg), "Sensor node %" PRIu16 " has opened a new connection", sensor_id);
            write_to_log_process(msg);
        }
        if(sbuffer_insert(buffer, &data) != SBUFFER_SUCCESS) exit(EXIT_FAILURE);

    } while (result == TCP_NO_ERROR);

    if(opened){
        snprintf(msg, sizeof(msg), "Sensor node %" PRIu16 " has closed the connection", sensor_id);
        write_to_log_process(msg);
    }
    
    tcp_close(&client);
    
    pthread_exit(NULL);
}

void *connmgr(void *arg){
    connmgr_args_t *args = (connmgr_args_t *) arg;
    tcpsock_t *server, *client;
    int conn_counter = 0;
    
    int MAX_CONN = args->max_conn;
    int PORT = args->port;
    buffer = args->buffer;

    pthread_t *workers = malloc(MAX_CONN * sizeof(pthread_t));
    if(workers == NULL) exit(EXIT_FAILURE);

    if (tcp_passive_open(&server, PORT) != TCP_NO_ERROR) exit(EXIT_FAILURE);
    do {
        if (tcp_wait_for_connection(server, &client) != TCP_NO_ERROR) exit(EXIT_FAILURE);

        if(pthread_create(&workers[conn_counter], NULL, worker, client)) exit(EXIT_FAILURE);

        conn_counter++;
        
    } while (conn_counter < MAX_CONN);

    for(int i = 0; i < conn_counter; i++){
        pthread_join(workers[i], NULL);
    }
    free(workers);

    if (tcp_close(&server) != TCP_NO_ERROR) exit(EXIT_FAILURE);
    
    sensor_data_t eos = {0, 0, 0};
    if (sbuffer_insert(buffer, &eos) != SBUFFER_SUCCESS) exit(EXIT_FAILURE);

    pthread_exit(NULL);

    return 0;
}

