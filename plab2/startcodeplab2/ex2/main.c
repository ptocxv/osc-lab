#include <stdio.h>
#include <sys/wait.h>
#include <unistd.h>
#include <string.h>

#define SIZE 25
#define READ_END 0
#define WRITE_END 1

int main(){

    char wmsg[SIZE] = "Hi There";
    char rmsg[SIZE];

    pid_t pid;
    int fd[2];

    if(pipe(fd) == -1){
        printf("Pipe failed\n");
        return 1;
    }

    pid = fork();

    if(pid < 0) { // fork failed
        printf("fork failed\n");
        return 1;
    }

    if(pid > 0){ // parent
        close(fd[READ_END]);
        write(fd[WRITE_END], wmsg, strlen(wmsg) + 1);
        close(fd[WRITE_END]);
    }
    else{ // child
        close(fd[WRITE_END]);
        read(fd[READ_END], rmsg, SIZE);
        for(int i = 0; i < strlen(rmsg); i++){
            if(rmsg[i] >= 65 && rmsg[i] <= 90) rmsg[i] += 32;
            else if(rmsg[i] >= 97 && rmsg[i] <= 122) rmsg[i] -= 32;
        }
        printf("%s\n", rmsg);
        close(fd[READ_END]);
    }

}