#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <stdlib.h>
#include <fcntl.h>
#include <string.h>
#include <errno.h>

int main (int argc, char **argv){
	pid_t pidFather = getpid();
	int fd = open (argv[1], O_RDWR);
	if (fd < 0){
		printf ("Error with the open function, error: %s\n", strerror(errno));
		exit (1);
	}
	int n = atoi(argv[2]);
	int first, second;
	for (int i = 0; i < n-1; i++){
		lseek(fd, 0, SEEK_SET);
		for (int j = 0; j < n - 1 - i; j++){
			if (fork() == 0){ //the child should read, eventually swap then write
				if (read(fd, &first, sizeof(int)) < 0 || read(fd, &second, sizeof(int)) < 0){
					printf ("Error occured reading integers: %s\n", strerror(errno));
					exit (1);
				}
				if (first < second){
					lseek(fd, -2*sizeof(int), SEEK_CUR);
					write (fd, &second, sizeof(int));
					write (fd, &first, sizeof(int));
				}
				lseek(fd, -sizeof(int), SEEK_CUR);
				return 0;
			}
			else{ //Father waits for the child
				wait (NULL);
			}
		}
	}
	
	close (fd);
	return 0;
}
