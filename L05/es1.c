#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <signal.h>

void handler_sum (int signo);
void handler_dif (int signo);
void handler_end (int signo);

volatile int a, b;
volatile int end = 0;
volatile int sig1 = 0;
volatile int sig2 = 0;
volatile int sum;

void handler_sum (int signo){
    sig1 = 1;
    sum = a+b;
}
void handler_dif (int signo){
    sig2 = 1;
    sum = a-b;
}
void handler_end (int signo){
    end = 1;
}

int main (){
    printf ("\n");
    signal (SIGUSR2, handler_sum);
    signal (SIGUSR1, handler_dif);
    signal (SIGINT, handler_end);
    printf ("Get two numbers separated by space\n");
    scanf ("%d %d", &a, &b);
    pid_t pid = getpid ();
    printf ("PID of the process is: %d\n", pid);
    while (end == 0){
        pause ();
        if (sig1){
            sig1 = 0;
            printf ("Sig1 arrived: %d\n", sum);
        }
        if (sig2){
            sig2 = 0;
            printf ("Sig2 arrived: %d\n", sum);
        }
    }
    return 0;
}