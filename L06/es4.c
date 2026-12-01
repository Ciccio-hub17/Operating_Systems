#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <math.h>
#include <wait.h>

int main (){
    int N;
    printf ("Give me a number <= 10\n");
    scanf ("%d", &N);
    if (N > 10){
        return 1;
    }

    int fd[2];
    pipe (fd);
    pid_t father = getpid();
    pid_t forkResult;

    for (int i = 1; i < N; i++){
        forkResult = fork();

        if (forkResult == 0){ //child
            close (fd[0]);
            double term = (exp(i))/(double)i;
            write (fd[1], &term, sizeof(double));
            close(fd[1]);
            return 0;
        }
    }
    close (fd[1]);
    double termTot = 0.0, sum = 0.0;
    while (read(fd[0], &termTot, sizeof(double)) > 0){
        sum += termTot;
    }
    printf ("%.2f\n", sum);
    close (fd[0]);
    return 0;
}