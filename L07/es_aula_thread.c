#include <stdio.h>
#include <pthread.h>
void *ramoF (void *arg);

void* ramoB (void* arg){
    printf ("B\n");
    return NULL;
}

void* ramoDGH (void* arg){
    pthread_t tF;
    printf ("D\n");
    pthread_create (&tF, NULL, ramoF, NULL);
    printf ("G\n");
    pthread_join (tF, NULL);
    printf ("H\n");
    return NULL;
}

void *ramoF (void *arg){
    printf ("F\n");
    return NULL;
}

int main (int argc, char **argv){
    pthread_t tB, tD;

    printf ("A\n");
    pthread_create (&tB, NULL, ramoB, NULL);
    pthread_create (&tD, NULL, ramoDGH, NULL);
    printf ("C\n");
    printf ("E\n");
    pthread_join (tB, NULL);
    pthread_join (tD, NULL);
    printf ("I\n");
    return 0;
}