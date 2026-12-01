#include <stdio.h>
#include <sys/types.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>

int main (){
    int fd[2];
    pipe (fd);
    if (fork ()){ //father
        close (fd[1]);
        char buf[4096], *p = buf;
        int tot = 0;
        while ((tot = read(fd[0], p, sizeof(buf)))){
            p += tot;
        }
        *p = '\0';
        printf ("%s", buf);
        close (fd[0]);
    }
    else{ //child
        close (fd[0]);
        FILE* input = fopen ("es3.txt", "r");
        char buf1 [4096];
        while (fgets (buf1, sizeof(buf1), input)){
            write (fd[1], buf1, sizeof(char)*(strlen(buf1)-1));
            write (fd[1], "\n", sizeof(char));
        }
        fclose (input);
        close (fd[1]);
    }

    return 0;
}