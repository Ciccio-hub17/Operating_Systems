#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <stdlib.h>
#include <sys/wait.h>

int main (int argc, char* argv[]){
	int firstType[3];
	int secondType[3];
	int index1 = 0;
	int index2 = 0;
	pid_t pidFather = getpid();
	int type1, type2;
	while (1){
		if (getpid () == pidFather){
			if (index1 < 3){
				int pidC = fork();
				if (pidC == 0){
					type1 = 1;
					type2 = 0;
				}
				else{
					firstType[index1++] = pidC;
				}
			}
			else if (index2 < 3){
				int pidC = fork();
				if (pidC == 0){
					type1 = 0; 
					type2 = 1;
				}
				else{
					secondType[index2++] = pidC;
				}
			}
			else{
				pid_t childTerminated = waitpid (-1, NULL, 0);
				for (int i = 0; i < 3; i++){
					if (firstType[i] == childTerminated){
						int pidC = fork();
						if (pidC == 0){
							type1 = 1;
							type2 = 0;
							
						}
						else{
							firstType[i] = pidC;
							printf ("New process of type 1 forked\n");
						}
					}
				}
				for (int i = 0; i < 3; i++){
					if (secondType[i] == childTerminated){
						int pidC = fork();
						if (pidC == 0){
							type2 = 1;
							type1 = 0;
						}
						else{
							secondType[i] = pidC;
							printf ("New process of type 2 forked\n");
						}
					}
				}
			}
		}
		else{
			if (type1){
				while(1){
					printf ("Type1: %d\n", rand());
				}
			}
			else{
				for (int i = 0; i < 50; i++){
					printf ("Type2: %d\n", rand());
				}
				exit(0);
			}
		}
	}

	return 0;
}
