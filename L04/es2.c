#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>

int main () {
    char str[100];
    int i;

    for (i=0; i<2; i++){
        if (fork()!=0) {
            sprintf (str, "echo system with i=%d", i);
            system (str);
        } else {
            if (fork() == 0){
                sprintf (str, "exec with i=%d", i);
                execlp ("echo", "myPgrm", str, NULL);
            }
        }
    }
    return (0);
} 