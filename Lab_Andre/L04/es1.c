#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>

int main (int argc, char **argv){
	int num;
	while (fscanf (stdin, "%d", &num) > 0){
		if (num % 2 == 0){
			fprintf (stdout, "%d\n", num);
		}
		else{
			fprintf (stderr, "%d\n", num);
		}

	}
	return 0;
}
