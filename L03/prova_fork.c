#include <stdio.h>
#include <sys/types.h>
#include <unistd.h>
#include <wait.h>

int main (){

    if (fork ()){
        printf ("ora tocca al padre con pid %d: ", getpid());
        wait (NULL);
    }
    else{
        printf ("Il figlio ha correttamente terminato con pid %d ", getpid());
    }
    return 0;
}