#include <stdio.h>
#include <unistd.h>
#include <signal.h>
#include <sys/types.h>

volatile int count = 0;

void hand_1 (int signo){
    count++;
    sleep (2);
}

void hand_2 (int signo){
    printf ("%d\n", count);
    count = 0;
}

int main (int argc, char** argv){

    signal (SIGUSR1, hand_1);
    signal (SIGUSR2, hand_2);

    printf ("PID: %d \n", getpid());

    while (1){
        pause ();
    }

    return 0;
}