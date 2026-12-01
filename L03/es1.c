#include <stdio.h>
#include <sys/types.h>
#include <unistd.h>

int main (int argc, char* argv[]){
	
	pid_t pid = getpid();
	for (int i = 0; i < 3; i++){
		if (getpid() == pid){
			int child = fork();
			if (child == 0){
				printf ("PID child %d : %d\n", i+1, getpid());
			}
		}
	}

	return 0;
}
