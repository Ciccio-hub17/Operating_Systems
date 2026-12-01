#include <stdio.h>
#include <unistd.h>
#include <pthread.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 51

typedef struct thread_arg{
	char file_input[MAX_LEN];
	char file_output[MAX_LEN];
	int *elements;
	int dim;
}thread_arg_t;

void read_file_in (thread_arg_t* arg){
	FILE* input = fopen (arg->file_input, "r");
	fscanf (input, "%d", &(arg->dim));
	arg->elements = malloc (arg->dim*sizeof(int));
	for (int i = 0; i < arg->dim; i++){
		fscanf (input, "%d", &(arg->elements[i]));
	}
	fclose(input);
}

void sort (thread_arg_t* arg){
	int min;
	for (int i = 0; i < arg->dim; i++){
		min = i;
		for (int j = i+1; j < arg->dim; j++){
			if (arg->elements[j] < arg->elements[min]){
				min = j;
			}
		}
		if (min != i){
			int temp = arg->elements[i];
			arg->elements[i] = arg->elements[min];
			arg->elements[min] = temp;
		}
	}
}

void write_file_out(thread_arg_t* arg){
	FILE* output = fopen (arg->file_output, "w");
	for(int i = 0; i < arg->dim; i++){
		fprintf (output, "%d\n", arg->elements[i]);
	}
	fclose (output);
	free(arg->elements);
}

void *thread_collector (void* arg){
	thread_arg_t* structure = (thread_arg_t *) arg;
	read_file_in (structure);
	sort(structure);
	write_file_out(structure);
	return NULL;
}

int main (int argc, char** argv){
	if (argc % 2 == 0){
		printf ("Wrong number of arguments\n");
		exit (1);
	}
	
	int N = argc-1;
	pthread_t threads[N/2];
	thread_arg_t args[N/2];
	for (int i = 1, j = 0; i < N; i+=2, j++){
		strcpy(args[j].file_input, argv[i]);
		strcpy(args[j].file_output, argv[i+1]);
	}
	for (int i = 0; i < N/2; i++){
		pthread_create (&threads[i], NULL, &thread_collector, &args[i]);
	}
	for (int i = 0; i < N/2; i++){
		pthread_join (threads[i], NULL);
	}
	return 0;
}
