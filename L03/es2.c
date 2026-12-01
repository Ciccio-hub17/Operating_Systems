#include <stdio.h>
#include <sys/types.h>
#include <unistd.h>
#include <stdlib.h>

int main (int argc, char* argv[]){
	if (!fork()) printf ("Process child 1 has PID: %d\n", getpid());
	else exit(0);

	if (!fork()) printf ("Process child 2 has PID: %d\n", getpid());
	else exit(0);

	if (!fork()) printf ("Process child 3 has PID: %d\n", getpid());
	else exit(0);

	return 0;
}
