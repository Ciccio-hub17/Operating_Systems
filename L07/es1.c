#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

void* thread1 (void* arg){
    printf ("Elaborazione primo thread\n");
    sleep(5);
    printf ("Il primo thread termina\n");
    return NULL;
}

void* thread2 (void* arg){
    printf ("Elaborazione secondo thread\n");
    sleep(5);
    printf ("Il secondo thread termina\n");
    return NULL;
}

int main (int argc, char ** argv){

    pthread_t t1, t2;

    pthread_create (&t1, NULL, thread1, NULL);
    printf ("Primo thread creato\n");
    pthread_create (&t2, NULL, thread2, NULL);
    printf ("Secondo thread creato\n");
    pthread_join (t1, NULL);
    pthread_join (t2, NULL);
    return 0;
}