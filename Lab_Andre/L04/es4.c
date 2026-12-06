#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include <signal.h>
#include <string.h>
#include <ctype.h>

void handler(int signo) {}

int main(int argc, char **argv) {
    pid_t supplier, consumer, sup_pid;
    FILE *fp;
    char str[101];
    int i;

    signal(SIGUSR1, handler);
    signal(SIGUSR2, handler);

    consumer = fork();
    if (consumer == 0) {
        pause();
        fp = fopen("file4.txt", "r");
        fscanf(fp, "%d", &sup_pid);
        fclose(fp);

        kill(sup_pid, SIGUSR2);

        while (1) {
            pause();
            fp = fopen("file4.txt", "r");
            fscanf(fp, "%s", str);
            fclose(fp);

            if (strcmp(str, "end") == 0) {
                break;
            }

            i = 0;
            while (str[i] != '\0') {
                printf("%c", toupper(str[i]));
                i++;
            }
            printf("\n");
            fflush(stdout);

            kill(sup_pid, SIGUSR2);
        }
        return 0;
    }

    supplier = fork();
    if (supplier == 0) {
        sleep(1);
        fp = fopen("file4.txt", "w");
        fprintf(fp, "%d\n", getpid());
        fclose(fp);

        kill(consumer, SIGUSR1);
        pause();

        while (1) {
            printf("Dammi una stringa\n");
            scanf("%s", str);

            fp = fopen("file4.txt", "w");
            fprintf(fp, "%s\n", str);
            fclose(fp);

            kill(consumer, SIGUSR1);

            if (strcmp(str, "end") == 0) {
                break;
            }

            pause();
        }
        return 0;
    }

    while (wait(NULL) > 0);
    return 0;
}