#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <pthread.h>
#include <semaphore.h>

sem_t semF, semS;

void* first (void * arg){
    while (1){
        sem_wait(&semF);
        sleep(1);
        printf ("TID: %ld\n", pthread_self());
        sem_post(&semS);
    }
    return NULL;
}

void* second (void * arg){
    while (1){
        sem_wait(&semS);
        sleep(1);
        printf ("TID: %ld\n", pthread_self());
        sem_post(&semF);
    }
    return NULL;
}


int main (int argc, char **argv){
    sem_init(&semF, 0, 1);
    sem_init(&semS, 0, 0);

    pthread_t thread1, thread2;

    pthread_create(&thread1, NULL, first, NULL);
    pthread_create(&thread2, NULL, second, NULL);

    pthread_join(thread1, NULL);
    pthread_join (thread2, NULL);

    sem_destroy(&semF);
    sem_destroy(&semS);

    return 0;
}