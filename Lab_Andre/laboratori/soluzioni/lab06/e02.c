/*
 *  Father and child print messages strictly alternated,
 *  synchronizing through two pipes (blocking read):
 *  - pipe p2c: father -> child
 *  - pipe c2p: child  -> father
 *  No sleep, no pause, no race conditions.
 *  The father sends 'E' (instead of 'X') to terminate the child.
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define NITER 10

static void father (int *, int *);
static void child (int *, int *);

int
main (void) {
  int p2c[2], c2p[2];
  pid_t pid;

  if (pipe (p2c) == -1 || pipe (c2p) == -1) {
    perror ("pipe");
    return (1);
  }

  pid = fork ();
  if (pid < 0) {
    perror ("fork");
    return (1);
  }
  if (pid == 0) {
    child (p2c, c2p);         /* never returns */
  }

  father (p2c, c2p);
  wait (NULL);

  return (0);
}

static void
father (int *p2c, int *c2p) {
  char c;
  int i;

  close (p2c[0]);             /* father writes on p2c */
  close (c2p[1]);             /* father reads from c2p */

  for (i=0; i<NITER; i++) {
    printf ("I'm the father (PID=%d)\n", (int) getpid ());
    /* Empty the buffer BEFORE waking up the child: otherwise, with
       stdout redirected to a file, messages would not alternate */
    fflush (stdout);

    c = 'X';
    if (write (p2c[1], &c, 1) != 1) {    /* wake up the child */
      perror ("write");
      exit (1);
    }
    if (read (c2p[0], &c, 1) != 1) {     /* wait for the child */
      fprintf (stderr, "Child terminated unexpectedly\n");
      exit (1);
    }
  }

  c = 'E';                               /* termination message */
  write (p2c[1], &c, 1);

  close (p2c[1]);
  close (c2p[0]);

  return;
}

static void
child (int *p2c, int *c2p) {
  char c;

  close (p2c[1]);             /* child reads from p2c */
  close (c2p[0]);             /* child writes on c2p */

  while (1) {
    /* EOF (read returns 0) is also treated as termination */
    if (read (p2c[0], &c, 1) != 1 || c == 'E')
      break;

    printf ("I'm the child  (PID=%d)\n", (int) getpid ());
    fflush (stdout);

    c = 'X';
    if (write (c2p[1], &c, 1) != 1) {    /* wake up the father */
      perror ("write");
      exit (1);
    }
  }

  close (p2c[0]);
  close (c2p[1]);
  exit (0);
}
