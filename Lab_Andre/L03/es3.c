#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 51

int main (int argc, char** argv){
	FILE* input = fopen(argv[1], "r");
	char commands[MAX_LEN][MAX_LEN];
	char* pointers[MAX_LEN];
	int i = 0;
	while(fscanf (input, "%s", commands[i]) == 1){
		if (strcmp(commands[i], "end") == 0){
			pointers[i] = NULL;
			i = 0;
			if (fork() == 0){
				execvp (commands[0], pointers);
			}
			wait (NULL);
		}
		else{
			pointers[i] = commands[i];
			i++;
		}
	}
	fclose (input);
	return 0;
}
