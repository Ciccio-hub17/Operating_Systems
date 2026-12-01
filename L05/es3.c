#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <signal.h>
#include <string.h>
#include <wait.h>
#include <unistd.h>

void handler_sig1 (int signo);
void handler_sigchild (int signo);

volatile int sig1 = 0;
volatile int sigchild = 0;

void handler_sig1 (int signo){
    sig1 = 1;
}
void handler_sigchild (int signo){
    sigchild = sigchild + 1;
}

int main (){
    pid_t pidF = getpid();
    int child1, child2;
    signal (SIGUSR1, handler_sig1);
    signal(SIGCHLD, handler_sigchild);
    child1 = fork();
    if (child1 != 0){ //father
        if (getpid() == pidF){ 
            child2 = fork();
            if (child2 == 0){ //child2
                while (sig1 == 0){
                    pause();
                }
                sig1 = 0;
                printf ("PID of the second child is: %d\n", getpid());
                FILE* input2 = fopen ("son2.txt", "r");
                char buf[51];
                int n2 = fread (buf, sizeof(char), 50, input2);
                buf[n2] = '\0';
                for (int i = 0; i < n2; i++){
                    printf ("%02x", buf[i]);
                }
                printf ("\n");
                printf ("Child2 terminated\n");
                fclose (input2);
                return 0;
            }
        }
        kill (child2, SIGUSR1);
        waitpid (child2, NULL, 0);
        kill (child1, SIGUSR1);
        while (sigchild != 2){
            pause();
        }
        printf ("Father terminated\n");
    }
    else{ //child 1
        
        while (sig1 == 0){
            pause();
        }
        sig1 = 0;
        FILE* input1 = fopen ("son1.txt", "r");
        printf ("PID of first child is: %d\n", getpid());
        char buf[51];
        int n = fread (buf, sizeof(char), 50, input1);
        buf[n] = '\0';
        for (int i = 0; i < n; i++){
            printf ("%02x", buf[i]);
        }
        printf ("\n");
        printf ("Child1 terminated\n");
        fclose (input1);
    }

    return 0;
}