#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <pthread.h>
#include <semaphore.h>

sem_t s1, s2, s3, s4, s5;

void* fA (void* arg){
    printf ("A\n");
    sem_post(&s1);
    sem_post(&s1);
    sem_post(&s1);
    return NULL;
}

void* fB (void* arg){
    sem_wait(&s1);
    printf ("B\n");
    sem_post(&s5);
    return NULL;
}

void* fC(void* arg){
    sem_wait(&s1);
    printf ("C\n");
    sem_post(&s2);
    sem_post(&s2);
    return NULL;
}

void* fD(void* arg){
    sem_wait(&s1);
    printf ("D\n");
    sem_post(&s4);
    return NULL;
}

void* fE(void* arg){
    sem_wait(&s2);
    printf ("E\n");
    sem_post(&s3);
    return NULL;
}

void* fF(void* arg){
    sem_wait(&s2);
    printf ("F\n");
    sem_post(&s3);
    return NULL;
}

void* fG (void *arg){
    sem_wait(&s3);
    sem_wait(&s3);
    printf ("G\n");
    sem_post(&s5);
    return NULL;
}

void *fH (void* arg){
    sem_wait(&s4);
    printf ("H\n");
    sem_post(&s5);
    return NULL;
}

void* fI(void* arg){
    sem_wait(&s5);
    sem_wait(&s5);
    sem_wait(&s5);
    printf ("I\n");
    return NULL;
}

int main (int argc, char **argv){
    pthread_t t[9];
    sem_init(&s1, 0, 0);
    sem_init(&s2, 0, 0);
    sem_init(&s3, 0, 0);
    sem_init(&s4, 0, 0);
    sem_init(&s5, 0, 0);

    pthread_create(&t[0], NULL, fA, NULL);
    pthread_create(&t[1], NULL, fB, NULL);
    pthread_create(&t[2], NULL, fC, NULL);
    pthread_create(&t[3], NULL, fD, NULL);
    pthread_create(&t[4], NULL, fE, NULL);
    pthread_create(&t[5], NULL, fF, NULL);
    pthread_create(&t[6], NULL, fG, NULL);
    pthread_create(&t[7], NULL, fH, NULL);
    pthread_create(&t[8], NULL, fI, NULL);

    pthread_join(t[0], NULL);
    pthread_join(t[1], NULL);
    pthread_join(t[2], NULL);
    pthread_join(t[3], NULL);
    pthread_join(t[4], NULL);
    pthread_join(t[5], NULL);
    pthread_join(t[6], NULL);
    pthread_join(t[7], NULL);
    pthread_join(t[8], NULL);

    sem_destroy(&s1);
    sem_destroy(&s2);
    sem_destroy(&s3);
    sem_destroy(&s4);
    sem_destroy(&s5);
    return 0;
}