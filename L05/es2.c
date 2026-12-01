#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <signal.h>
#include <string.h>
#include <stdlib.h>

typedef enum {SUM, DIFFERENCE, TERMINATION} types;

int main (int argc, char** argv){
    if (argc != 3){
        printf ("Error in argument\n");
        exit(1);
    }

    pid_t pid = atoi(argv[1]);
    char command [3][20] = {"somma\0", "differenza\0", "fine\0"};
    int choice = 0;
    while (choice != 3){
        if (strcmp(argv[2], command[choice]) == 0){
            break;
        }
        choice++;
    }
    switch (choice){
        case SUM:
            kill (pid, SIGUSR2);
            break;
        case DIFFERENCE:
            kill (pid, SIGUSR1);
            break;
        case TERMINATION:
            kill (pid, SIGINT);
            break;
        default:
            printf ("Error in the command\n");
            break;
    }
    return 0;
    
}