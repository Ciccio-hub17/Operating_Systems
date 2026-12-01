#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <stdlib.h>
#include <sys/wait.h>

int main (int argc, char ** argv){
	printf ("P1, %d\n", getpid());
	printf ("P2, %d\n", getpid());
	pid_t pidFather = fork();
	if (pidFather != 0){ //ramo di sinistra
		if (fork() != 0){
			printf("P5, %d\n", getpid());
			wait(NULL);
		}
		else{
			printf ("P4, %d\n", getpid());
			return 0;
		}
		printf ("P7, %d\n", getpid());
		wait (NULL);
		printf ("P9, %d\n", getpid());
		return 0;
	}
	else{ //ramo di destra
		printf ("P3, %d\n", getpid());
		if (fork() != 0){
			wait(NULL);
		}
		else{
			printf ("P6, %d\n", getpid());
			return 0;
		}
		printf("P8, %d\n", getpid());
		return 0;
	}
	return 0;

}
