#include <stdio.h>
#include <pthread.h>
#include <unistd.h>
#include <string.h>

char str [20];

void* thread (void* arg){
    while (strcmp (str, "exit\0") != 0){
        sleep(1);
        if (strcmp(str, "casa\0") == 0 || strcmp(str, "house\0") == 0){
            printf ("Casa rilevata\n");
        }
    }
    return NULL;
}

int main (int argc, char ** argv){
    pthread_t t1;
    pthread_create (&t1, NULL, thread, NULL);
    printf("Inizia a darmi tante stringhe\n");
    while (strcmp (str, "exit\0") != 0){
        scanf ("%s", str);
    }

    pthread_join (t1, NULL);
    return 0;
}