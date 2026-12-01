/*
 *  Exercise 04 (optional) - a minimal shell
 *
 *  Usage: ./e04
 *
 *  Repeatedly:
 *  - reap the background commands terminated in the meantime
 *    (waitpid with WNOHANG: non-blocking) and print their status
 *  - print the prompt and read a command line
 *  - split the line into words (strtok); an empty line is ignored
 *  - internal commands, executed by the shell itself:
 *      exit      terminate the shell (also at end of file)
 *      cd dir    change the current directory with chdir: it MUST
 *                be internal, since a child would change only its
 *                own current directory, not the shell one
 *  - any other command is executed by a child with execvp:
 *      cmd args       foreground: the shell waits for it (waitpid)
 *                     and prints its exit status
 *      cmd args &     background: the shell does not wait, it
 *                     prints the child PID and goes on.
 *  If execvp fails the child terminates with _exit(127) (see the
 *  comment of exercise 03: _exit does not touch the stdio streams
 *  shared with the father).
 *  The termination status is decoded with WIFEXITED/WEXITSTATUS and
 *  WIFSIGNALED/WTERMSIG.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define LEN 1024             /* max length of a command line */
#define MAXARGS 64           /* max words in a command */

static void printStatus (pid_t pid, int status) {
  if (WIFEXITED (status))
    printf ("[%d] exit status %d\n", (int) pid, WEXITSTATUS (status));
  else if (WIFSIGNALED (status))
    printf ("[%d] terminated by signal %d\n", (int) pid, WTERMSIG (status));
}

int main (void) {
  char line[LEN], *args[MAXARGS+1], *w;
  int n, background, status;
  pid_t pid;

  while (1) {
    /* background commands terminated in the meantime */
    while ((pid = waitpid (-1, &status, WNOHANG)) > 0) {
      printf ("Background ");
      printStatus (pid, status);
    }

    printf ("myShell> ");
    fflush (stdout);
    if (fgets (line, LEN, stdin) == NULL) {
      printf ("\n");
      break;                 /* end of file (Ctrl-D) */
    }

    n = 0;
    for (w = strtok (line, " \t\n"); w != NULL && n < MAXARGS;
         w = strtok (NULL, " \t\n"))
      args[n++] = w;
    if (n == 0)
      continue;              /* empty line */

    background = (strcmp (args[n-1], "&") == 0);
    if (background && --n == 0)
      continue;              /* line containing only "&" */
    args[n] = NULL;

    /* internal commands */
    if (strcmp (args[0], "exit") == 0)
      break;
    if (strcmp (args[0], "cd") == 0) {
      if (chdir (n > 1 ? args[1] : getenv ("HOME")) == -1)
        perror ("cd");
      continue;
    }

    /* external commands */
    fflush (stdout);
    pid = fork ();
    if (pid < 0) {
      perror ("fork");
      continue;
    }
    if (pid == 0) {
      execvp (args[0], args);
      perror (args[0]);
      _exit (127);
    }

    if (background) {
      printf ("[%d] started in background\n", (int) pid);
    } else {
      waitpid (pid, &status, 0);   /* wait for THIS child */
      printStatus (pid, status);
    }
  }

  /* wait for the background commands still running */
  while ((pid = wait (&status)) > 0) {
    printf ("Background ");
    printStatus (pid, status);
  }

  return (0);
}
