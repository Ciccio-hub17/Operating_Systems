#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include <errno.h>
#include <signal.h>

void handlerFather (int signo){
	printf ("Father woke-up\n");
	return;
}

void handlerChild (int signo){
	printf ("Child woke-up\n");
	return;
}

int main (int argc, char** argv){
	signal (SIGUSR1, handlerFather);
	signal (SIGUSR2, handlerChild);
	pid_t pidFather = getpid();
	pid_t pidChild;
	if ((pidChild = fork()) == 0){
		while (1){
			kill (pidFather, SIGUSR1);
			
			pause();
		}
	}
	else{
		while(1){
			kill (pidChild, SIGUSR2);
			
			pause();
		}
	}
	return 0;
}
