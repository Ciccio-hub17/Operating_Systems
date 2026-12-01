/*
 *  Father and child print a message alternately,
 *  synchronizing through SIGUSR1.
 *  Terminate with Ctrl-C (it reaches both processes).
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/types.h>

static void signalHandler (int);
static void father (pid_t);
static void child (pid_t);

int
main (void) {
  pid_t pid;

  /* The handler is installed BEFORE fork: the child inherits it.
     Otherwise a SIGUSR1 reaching the child before signal() would
     terminate it (default action). */
  if (signal (SIGUSR1, signalHandler) == SIG_ERR) {
    fprintf (stderr, "Signal Handler Error.\n");
    return (1);
  }

  pid = fork ();
  if (pid < 0) {
    perror ("fork");
    return (1);
  }

  if (pid == 0) {
    // Child Running
    child (getppid ());
  } else {
    // Father Running
    father (pid);
  }

  return (0);
}

/* A signal handler receives the signal number */
static void
signalHandler (
  int sig
) {
  (void) sig;
  return;
}

static void
father (
  pid_t pid
) {
  fprintf (stdout, "Father Running: pid=%d, childPid=%d\n",
    (int) getpid (), (int) pid);
  fflush (stdout);

  while (1) {
    sleep (2);              /* gives the child the time to reach pause() */
    kill (pid, SIGUSR1);
    pause ();
    fprintf (stdout, "Father Woke-up\n");
    fflush (stdout);
  }

  return;
}

static void
child (
  pid_t pid
) {
  fprintf (stdout, "Child Running: pid=%d, fatherPid=%d\n",
    (int) getpid (), (int) pid);
  fflush (stdout);

  while (1) {
    pause ();
    fprintf (stdout, "Child Woke-up\n");
    fflush (stdout);
    sleep (2);              /* gives the father the time to reach pause() */
    kill (pid, SIGUSR1);
  }

  return;
}
