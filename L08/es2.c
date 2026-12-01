#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <pthread.h>
#include <stdlib.h>

volatile int N;

typedef struct thread_arg{
	int n_start;
	int n_end;
}thread_arg_t;

void* control (void* arg){
	int* result = malloc (sizeof(int));
	*result = 0;
	thread_arg_t* structure = (thread_arg_t *) arg;
	for (int i = structure->n_start; i < structure->n_end; i++){
		if (N%i == 0){
			*result = 1;
			return result;
		}
	}
	return result;
}

int main (int argc, char **argv){
	if (argc != 3){
		printf ("Error with the number of arguments, you need to put 2\n");
		return 1;
	}

	N = atoi(argv[1]);
	int P = atoi(argv[2]);
	int slice = (N/2)/P+1;
	thread_arg_t args[P];
	pthread_t threads[P];
	int* result;
	for (int i = 2, j = 0; i < N/2-1; i+= slice, j++){
		args[j].n_start = i;
		args[j].n_end = (i + slice - 1 > N / 2) ? (N / 2) : (i + slice - 1);
	}
	for (int i = 0; i < P; i++){
		pthread_create (&threads[i], NULL, &control, &args[i]);
	}
	for (int i = 0; i < P; i++){
		pthread_join (threads[i], (void**)&result);
		if (*result == 1){
			printf ("Number is not prime\n");
			free (result);
			return 0;
		}
		free (result);
	}
	printf ("Number is prime\n");
	return 0;
}
