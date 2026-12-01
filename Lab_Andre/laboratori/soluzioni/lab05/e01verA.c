/*
 *  StQ 27.11.2013 - rev. 2026
 *  Print-out binary numbers with concurrency
 *  No order is imposed: the two children of each node run concurrently
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

static void binary (int *, int);

int
main (
  int argc,
  char *argv[]
  )
{
  int n;
  int *vet;

  if (argc < 2 || (n = atoi (argv[1])) <= 0) {
    fprintf (stderr, "Run it as: %s n (n > 0)\n", argv[0]);
    exit (1);
  }

  vet = (int *) malloc (n * sizeof (int));
  if (vet == NULL) {
    fprintf (stderr, "Allocation Error.\n");
    exit (1);
  }

  printf ("Binary Numbers:\n");
  /* Empty the stdio buffer, otherwise every child inherits (and prints)
     a copy of it when stdout is redirected to a file or a pipe */
  fflush (stdout);

  binary (vet, n);   /* never returns */

  return 0;
}

static void
binary (
  int *vet,
  int n
  )
{
  int i, j;
  pid_t pid1, pid2;

  for (i=0; i<n; i++) {
    pid1 = fork ();
    if (pid1 < 0) {
      perror ("fork"); exit (1);
    }
    if (pid1 == 0) {
      // Child 1: fix bit i to 0 and go on with bit i+1
      vet[i] = 0;
      continue;
    }

    pid2 = fork ();
    if (pid2 < 0) {
      perror ("fork"); exit (1);
    }
    if (pid2 == 0) {
      // Child 2: fix bit i to 1 and go on with bit i+1
      vet[i] = 1;
      continue;
    }

    // Father: wait for both children (no zombies, no orphans) and stop
    wait (NULL);
    wait (NULL);
    exit (0);
  }

  // Leaf process (i == n): print its number
  for (j=0; j<n; j++) {
    printf ("%d", vet[j]);
  }
  printf ("\n");
  exit (0);
}
