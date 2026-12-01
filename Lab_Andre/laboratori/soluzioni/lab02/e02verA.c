/*
 *  Exercise 02 - version A (iterative)
 *
 *  Usage: ./e02verA n t
 *
 *  Each process creates two children and terminates; after n levels
 *  2^n leaf processes are running: each one sleeps t seconds and
 *  prints a termination message.
 *  - At iteration i (0 <= i < n) every process executes two forks:
 *    the two children go on with iteration i+1, the father prints a
 *    message and terminates.
 *  - "counter" is the level (depth) of the process in the tree.
 *  - setbuf (stdout, NULL): stdout unbuffered, so that no message is
 *    duplicated by fork when stdout is redirected (see exercise 01).
 *  - Since every father terminates before its children, the leaves
 *    become orphans and are adopted by init (or by a "subreaper"
 *    process, e.g., systemd --user): their PPID changes (compare the
 *    PPID printed at the beginning and at the end).
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>

int main (int argc, char *argv[]) {
  pid_t pid;
  int i, n, t, counter = 0;

  if (argc != 3 || (n = atoi (argv[1])) < 0 || (t = atoi (argv[2])) < 0) {
    fprintf (stderr, "Usage: %s n t (n >= 0, t >= 0)\n", argv[0]);
    return (1);
  }

  setbuf (stdout, NULL);

  printf ("PID=%d; PPID=%d; level=%d\n", (int) getpid (), (int) getppid (),
    counter);

  for (i=0; i<n; i++) {
    pid = fork ();
    if (pid < 0) {
      perror ("fork");
      exit (1);
    }
    if (pid > 0) {
      /* father: second child */
      pid = fork ();
      if (pid < 0) {
        perror ("fork");
        exit (1);
      }
      if (pid > 0) {
        /* father: both children created, terminate */
        printf ("PID=%d (level %d) exiting\n", (int) getpid (), counter);
        exit (0);
      }
    }
    /* first or second child: one level deeper */
    counter++;
    printf ("PID=%d; PPID=%d; level=%d\n", (int) getpid (),
      (int) getppid (), counter);
  }

  /* leaf */
  printf ("Leaf PID=%d; PPID=%d: sleep %d s\n", (int) getpid (),
    (int) getppid (), t);
  sleep (t);
  printf ("Leaf PID=%d; PPID=%d: END\n", (int) getpid (), (int) getppid ());

  return (0);
}
