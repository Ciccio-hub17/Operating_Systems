/*
 *  Exercise 02 - version B (recursive)
 *
 *  Usage: ./e02verB n t
 *
 *  Same behaviour as version A, with a recursive function:
 *  createChildren (n) creates two children (the father terminates),
 *  and each child calls createChildren (n-1); for n == 0 the process
 *  is a leaf and returns.
 *  The check n >= 0 is essential: with n < 0 the condition
 *  "if (n)" would always be true and the recursion would never end,
 *  doubling the processes at each level (fork bomb).
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>

static void createChildren (int n) {
  pid_t pid;

  if (n <= 0)
    return;                  /* leaf */

  pid = fork ();
  if (pid < 0) {
    perror ("fork");
    exit (1);
  }
  if (pid > 0) {
    pid = fork ();
    if (pid < 0) {
      perror ("fork");
      exit (1);
    }
    if (pid > 0)
      exit (0);              /* father: both children created */
  }
  createChildren (n-1);      /* each child: next level */
}

int main (int argc, char **argv) {
  int n, t;

  if (argc != 3 || (n = atoi (argv[1])) < 0 || (t = atoi (argv[2])) < 0) {
    fprintf (stderr, "Usage: %s n t (n >= 0, t >= 0)\n", argv[0]);
    return (1);
  }

  setbuf (stdout, NULL);

  createChildren (n);
  printf ("Leaf %d (PPID %d) - sleep %d seconds\n", (int) getpid (),
    (int) getppid (), t);
  sleep (t);
  printf ("Leaf %d (PPID %d) - END\n", (int) getpid (), (int) getppid ());

  return (0);
}
