#include <stdio.h>
#include <unistd.h>
#include <signal.h>
#include <sys/types.h>
#include <wait.h>
#include <stdlib.h>

volatile int nChilds = 0;

void handlerChild (int signo){
    int status;
    pid_t pid;
    while ((pid = waitpid (0, &status, WNOHANG))){
        if (pid == -1){
            return;
        }
        printf ("Child PID: %d; Exit STATUS: %d\n", pid, status);
        nChilds++;
    }
}



int main (int argc, char ** argv){
    if (argc != 2){
        printf ("Not enough arguments\n");
        exit (1);
    }

    signal (SIGCHLD, handlerChild);

    int N = atoi (argv[1]);

    pid_t pidFather = getpid ();
    int forkResult;

    for (int i = 0; i < N; i++){
        if (getpid() == pidFather){ //father
            forkResult = fork();
        } 

        if (forkResult == 0){ //child i
            sleep (i);
            return 0;
        }
    }

    while (nChilds != N){
        pause();
    }

    return 0;
}