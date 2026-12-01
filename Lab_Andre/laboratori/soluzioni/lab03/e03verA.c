/*
 *  Exercise 03 - version A (commands terminated by "end")
 *
 *  Usage: ./e03verA commandFile
 *
 *  The file contains groups of strings, each one terminated by the
 *  string "end"; each group is a command with its arguments, e.g.:
 *    ls -laR end
 *    mkdir tmpDir end
 *
 *  1. system: the strings of each command are concatenated in a
 *     single string, executed by system (which waits for its
 *     termination): the commands are executed one after the other.
 *  2. exec: the strings of each command are stored in a vector of
 *     strings (argv) terminated by NULL; every 3 seconds the program
 *     creates a child that executes the command with execvp.
 *     If execvp fails the child MUST terminate: otherwise it would
 *     go on executing the rest of the program, i.e., the following
 *     commands, together with its parent.
 *     It must terminate with _exit, NOT with exit: exit closes the
 *     stdio streams, including the input FILE inherited from the
 *     father, and glibc then moves back the file offset to the
 *     position actually read by the program (the stdio buffer has
 *     read ahead). The file descriptor, and its offset, is SHARED
 *     with the father, which would then read again (and execute
 *     again) part of the file. _exit terminates without touching
 *     the stdio streams.
 *     The father does not wait for each command (they may overlap if
 *     a command lasts more than 3 seconds) but reaps the terminated
 *     children (waitpid with WNOHANG) and, at the end, waits for all
 *     of them (no zombies).
 *  - The output is flushed (fflush) before system and fork: otherwise,
 *    with stdout redirected, the messages could appear after the
 *    output of the commands.
 *  - Limits on the number and length of the strings are checked
 *    (no buffer overflow).
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAXARGS 32           /* max strings in a command */
#define LEN     256          /* max length of a string */
#define MAXCMD  (MAXARGS*LEN)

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
  char tmp[LEN], command[MAXCMD];

  fp = fopen (name, "r");
  if (fp == NULL) {
    fprintf (stderr, "Error opening file %s\n", name);
    exit (1);
  }

  command[0] = '\0';
  while (fscanf (fp, "%255s", tmp) == 1) {
    if (strcmp (tmp, "end") != 0) {
      if (strlen (command) + strlen (tmp) + 2 > MAXCMD) {
        fprintf (stderr, "Command too long\n");
        exit (1);
      }
      strcat (command, tmp);
      strcat (command, " ");
    } else {
      printf ("Command: %s\n", command);
      fflush (stdout);
      system (command);      /* waits for the command termination */
      command[0] = '\0';
    }
  }
  fclose (fp);
}

static void runExec (const char *name) {
  FILE *fp;
  char *args[MAXARGS+1];     /* +1: final NULL */
  char tmp[LEN];
  int i, n;
  pid_t pid;

  fp = fopen (name, "r");
  if (fp == NULL) {
    fprintf (stderr, "Error opening file %s\n", name);
    exit (1);
  }

  n = 0;
  while (fscanf (fp, "%255s", tmp) == 1) {
    if (strcmp (tmp, "end") != 0) {
      if (n == MAXARGS) {
        fprintf (stderr, "Too many arguments\n");
        exit (1);
      }
      args[n++] = strdup (tmp);
    } else if (n > 0) {
      args[n] = NULL;        /* argv must be terminated by NULL */

      printf ("Command:");
      for (i=0; i<n; i++)
        printf (" %s", args[i]);
      printf ("\n");
      fflush (stdout);

      pid = fork ();
      if (pid < 0) {
        perror ("fork");
        exit (1);
      }
      if (pid == 0) {
        execvp (args[0], args);
        perror (args[0]);    /* only if execvp fails */
        _exit (127);
      }

      for (i=0; i<n; i++)
        free (args[i]);
      n = 0;

      sleep (3);             /* one command every 3 seconds */
      while (waitpid (-1, NULL, WNOHANG) > 0)
        ;                    /* reap the terminated children */
    }
  }
  fclose (fp);

  while (wait (NULL) > 0)    /* wait for the remaining children */
    ;
}
