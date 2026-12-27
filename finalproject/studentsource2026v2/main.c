#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <unistd.h>
#include <time.h>
#include <pthread.h>

#include "config.h"
#include "connmgr.h"
#include "sbuffer.h"

#include "sensor_db.h"
#include "datamgr.h"

#define READ_END 0
#define WRITE_END 1
#define BUFFER_SIZE 256

static pid_t pid;
static int fd[2];
pthread_mutex_t logMutex; // guarantee only 1 thread writes to the pipe at a time

int create_log_process(){

    if(pipe(fd) == -1){
        printf("pipe failed\n");
        return 1;
    }

    pid = fork();

    if(pid < 0) { // fork failed
        printf("fork failed\n");
        return 1;
    }

    if(pid > 0){ // parent
        close(fd[READ_END]);
    }
    else{ // child
        close(fd[WRITE_END]);
        int sequence_number = 1;
        char log_msg[BUFFER_SIZE];
        FILE *logfile = fopen("gateway.log", "w");
        if(logfile == NULL) _exit(EXIT_FAILURE);

        while((read(fd[READ_END], log_msg, BUFFER_SIZE)) > 0){
            
            time_t timestamp = time(NULL);
            // "%s" writes only until "\0" -> padding is ignored
            fprintf(logfile, "%d %ld %s\n", sequence_number,(long)timestamp, log_msg);
            sequence_number++;
            
            // immediately write the log message to the log file, not storing it in memory
            fflush(logfile);
        }
        fclose(logfile);
        close(fd[READ_END]);
        _exit(EXIT_SUCCESS);
    }
    return 0;
}

int write_to_log_process(char *msg){
    if(pid > 0){ // parent
        
        char msg_padding[BUFFER_SIZE] = "\0"; // create buffer of size BUFFER_SIZE
        snprintf(msg_padding, sizeof msg_padding, "%s", msg); // copy msg into the buffer -> padding after meaningful msg

        pthread_mutex_lock(&logMutex);

        write(fd[WRITE_END], msg_padding, BUFFER_SIZE);

        pthread_mutex_unlock(&logMutex);
    }
    else{ // child
        
    }
    return 0;
}

int end_log_process(){
    if(pid > 0){ // parent
        close(fd[WRITE_END]);
        wait(NULL);
    }
    else{ // child
        
    }
    return 0;

}

int main(int argc, char *argv[]){
    if(argc < 3) {
    	printf("Please provide the right arguments: first the port, then the max nb of clients");
    	return -1;
    }

    if(create_log_process() != 0) return EXIT_FAILURE;

    sbuffer_t *buffer;
    if(sbuffer_init(&buffer) != SBUFFER_SUCCESS) return EXIT_FAILURE;

    connmgr_args_t connmgr_args = {.port = atoi(argv[1]), .max_conn = atoi(argv[2]), .buffer = buffer};

    pthread_t connection_thread, storage_thread, data_thread;
    if(pthread_create(&data_thread, NULL, datamgr_thread, buffer) != 0) exit(EXIT_FAILURE);
    if(pthread_create(&connection_thread, NULL, connmgr, &connmgr_args) != 0) exit(EXIT_FAILURE);
    if(pthread_create(&storage_thread, NULL, storagemgr_thread, buffer) != 0) exit(EXIT_FAILURE);

    pthread_join(connection_thread, NULL);
    pthread_join(storage_thread, NULL);
    pthread_join(data_thread, NULL);

    sbuffer_free(&buffer);
    end_log_process();

    end_log_process();
    return 0;
}