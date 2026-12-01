/*
 *  Print-out binary numbers with concurrency
 *  Output order fixed <-> Reduced concurrency
 *  (the father waits for the first child before creating the second one)
 */

#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <unistd.h>

int
main (
  int argc,
  char *argv[]
)
{
  int i, j, n, *vet;
  pid_t pid;

  if (argc < 2 || (n = atoi (argv[1])) <= 0) {
    fprintf (stderr, "Run it as: %s n (n > 0)\n", argv[0]);
    exit (1);
  }

  vet = (int *) malloc (n * sizeof (int));
  if (vet == NULL) {
    fprintf (stderr, "Allocation Error.\n");
    exit (1);
  }

  fprintf (stdout, "Output:\n");
  /* Empty the stdio buffer before forking (see version A) */
  fflush (stdout);

  for (i=0; i<n; i++) {
    vet[i] = 0;
    pid = fork ();
    if (pid < 0) {
      perror ("fork"); exit (1);
    }
    if (pid > 0) {
      // Father: wait for child "0", then create child "1"
      wait (NULL);
      vet[i] = 1;
      pid = fork ();
      if (pid < 0) {
        perror ("fork"); exit (1);
      }
      if (pid > 0) {
        // Father: wait for child "1" and terminate
        wait (NULL);
        exit (0);
      }
    }
    // Children go on with bit i+1
  }

  // Leaf process (i == n)
  for (j=0; j<n; j++) {
    printf ("%d", vet[j]);
  }
  printf ("\n");
  free (vet);

  return 0;
}
