/*
 *  Exercise 03 - version B (one command per line, no "end")
 *
 *  Usage: ./e03verB commandFile
 *
 *  Same as version A, but each line of the file is a command (the
 *  end of line '\n' terminates the strings of a command), e.g.:
 *    ls -laR
 *    mkdir tmpDir
 *  - system: the whole line is the command string
 *  - exec: the line is split into words with strtok (separators:
 *    blanks, tabs, '\n'), stored in the vector args, terminated by
 *    NULL and passed to execvp.
 *  See version A for the other comments (fflush, _exit after a failed
 *  execvp, waitpid/wait).
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAXARGS 32           /* max words in a command */
#define LEN     1024         /* max length of a line */

static void runSystem (const char *);
static void runExec (const char *);

int main (int argc, char *argv[]) {
  if (argc != 2) {
    fprintf (stderr, "Usage: %s commandFile\n", argv[0]);
    return (1);
  }

  printf ("*** system ***\n");
  runSystem (argv[1]);

  printf ("*** exec ***\n");
  runExec (argv[1]);

  return (0);
}

static void runSystem (const char *name) {
  FILE *fp;
  char line[LEN];

  fp = fopen (name, "r");
  if (fp == NULL) {
    fprintf (stderr, "Error opening file %s\n", name);
    exit (1);
  }

  while (fgets (line, LEN, fp) != NULL) {
    line[strcspn (line, "\n")] = '\0';   /* remove the '\n' */
    if (line[strspn (line, " \t")] == '\0')
      continue;                          /* skip empty lines */
    printf ("Command: %s\n", line);
    fflush (stdout);
    system (line);
  }
  fclose (fp);
}

static void runExec (const char *name) {
  FILE *fp;
  char line[LEN], *args[MAXARGS+1], *w;
  int n;
  pid_t pid;

  fp = fopen (name, "r");
  if (fp == NULL) {
    fprintf (stderr, "Error opening file %s\n", name);
    exit (1);
  }

  while (fgets (line, LEN, fp) != NULL) {
    n = 0;
    for (w = strtok (line, " \t\n"); w != NULL; w = strtok (NULL, " \t\n")) {
      if (n == MAXARGS) {
        fprintf (stderr, "Too many arguments\n");
        exit (1);
      }
      args[n++] = w;         /* pointers into line */
    }
    if (n == 0)
      continue;              /* empty line */
    args[n] = NULL;

    printf ("Command: %s ...\n", args[0]);
    fflush (stdout);

    pid = fork ();
    if (pid < 0) {
      perror ("fork");
      exit (1);
    }
    if (pid == 0) {
      execvp (args[0], args);
      perror (args[0]);
      _exit (127);
    }

    sleep (3);
    while (waitpid (-1, NULL, WNOHANG) > 0)
      ;
  }
  fclose (fp);

  while (wait (NULL) > 0)
    ;
}
