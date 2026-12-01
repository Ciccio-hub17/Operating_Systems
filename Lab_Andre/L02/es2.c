#include <stdio.h>
#include <unistd.h>
#include <wait.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

int main (int argc, char **argv){

    if (argc != 3){
        printf ("You need to put 3 arguments\n");
        return 1;
    }

    int n = atoi (argv[1]);
    int t = atoi(argv[2]);
    int i;
    for (i = 0; i < n; i++){
        int result1 = fork();
        int result2;
        if (result1 != 0){
            result2 = fork();
        }
        if (result1 != 0 && result2 != 0){
            break;
        }
    }
    if (i == n){
        sleep(t);
        printf ("Ultimo figlio\n");
    }
    return 0;
}