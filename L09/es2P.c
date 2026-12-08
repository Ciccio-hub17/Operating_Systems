#include<stdio.h>
#include <unistd.h>
#include <pthread.h>
#include <semaphore.h>
#include <stdlib.h>
#include <sys/wait.h>

int fd[9][2];

void fA (){
    int n;
    while (1){
        read(fd[0][0], &n, sizeof(int));
        sleep(1);
        printf (" A\n");
        write (fd[1][1], &n, sizeof(int));
        write (fd[2][1], &n, sizeof(int));
        write (fd[3][1], &n, sizeof(int));
    }
}

void fB(){
    int n;
    while (1){
        read(fd[1][0], &n, sizeof(int));
        sleep(1);
        printf ("B ");
        fflush(stdout);
        write (fd[8][1], &n, sizeof(int));
    }
}

void fC(){
    int n;
    while (1){
        read(fd[2][0], &n, sizeof(int));
        sleep(1);
        printf (" C ");
        fflush(stdout);
        write (fd[4][1], &n, sizeof(int));
        write (fd[5][1], &n, sizeof(int));
    }

}

void fD() {
    int n;
    while (1){
        read(fd[3][0], &n, sizeof(int));
        sleep(1);
        printf (" D \n");
        write (fd[7][1], &n, sizeof(int));
    }

}

void fE() {
    int n;
    while (1){
        read(fd[4][0], &n, sizeof(int));
        sleep(1);
        printf (" E ");
        fflush(stdout);
        write (fd[6][1], &n, sizeof(int));
    }

}

void fF(){
    int n;
    while (1){
        read(fd[5][0], &n, sizeof(int));
        sleep(1);
        printf (" F \n");
        write (fd[6][1], &n, sizeof(int));
    }

}

void fG(){
    int n;
    while (1){
        read(fd[6][0], &n, sizeof(int));
        read(fd[6][0], &n, sizeof(int));
        sleep(1);
        printf (" G ");
        fflush(stdout);
        write (fd[8][1], &n, sizeof(int));
    }

}

void fH(){
    int n;
    while (1){
        read(fd[7][0], &n, sizeof(int));
        sleep(1);
        printf (" H \n");
        write (fd[8][1], &n, sizeof(int));
    }

}

void fI(){
    int n;
    while (1){
        read(fd[8][0], &n, sizeof(int));
        read(fd[8][0], &n, sizeof(int));
        read(fd[8][0], &n, sizeof(int));
        sleep(1);
        printf (" I\n ");
        write (fd[0][1], &n, sizeof(int));
    }

}

int main (int argc, char** argv){

    for (int i = 0; i < 9; i++){
        pipe(fd[i]);
    }
    int n = 1;
    write (fd[0][1], &n, sizeof(int));

    if (fork() == 0){
        fA();
    }
    else if (fork() == 0){
        fB();
    }
    else if (fork () == 0){
        fC();
    }
    else if (fork() == 0){
        fD();
    }
    else if (fork() == 0){
        fE();
    }
    else if (fork() == 0){
        fF ();
    }
    else if (fork () == 0){
        fG ();
    }
    else if (fork() == 0){
        fH();
    }
    else if (fork() == 0){
        fI();
    }

    while (wait(NULL) > 0);

    return 0;
}