#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <unistd.h>
#include <string.h>
#include <time.h>

#include "logger.h"

#define READ_END 0
#define WRITE_END 1
#define BUFFER_SIZE 256

pid_t pid;
int fd[2];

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
        ssize_t log_msg_size;
        while((log_msg_size = read(fd[READ_END], log_msg, BUFFER_SIZE - 1)) > 0){
            
            // readln : read till "\n" instead of "\0" ?
            log_msg[log_msg_size] = '\0';      
            time_t timestamp = time(NULL);

            fprintf(logfile, "%d - %ld - %s\n", sequence_number,(long)timestamp, log_msg);
            sequence_number++;
            
            fflush(logfile);
        }
        fclose(logfile);
        close(fd[READ_END]);
        exit(EXIT_SUCCESS);
    }
    return 0;
}

int write_to_log_process(char *msg){
    if(pid > 0){ // parent
        write(fd[WRITE_END], msg, BUFFER_SIZE-1);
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