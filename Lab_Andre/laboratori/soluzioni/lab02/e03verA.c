/*
 *  Exercise 03 - version A
 *  Precedence graph with fork and wait.
 *
 *  Precedence graph (all the arcs are directed downwards):
 *
 *          P1
 *         /  \
 *       P2    P3
 *      /  \   | \
 *    P4   P5  |  P6
 *      \  /    \ /
 *       P7      P8
 *         \    /
 *           P9
 *
 *  Processes: the main process executes P1, P2, P4, P7 and P9; its
 *  first child executes P3 and P8; the child of P2 executes P5, the
 *  child of P3 executes P6. The "sequential" arcs (e.g., P3 -> P8)
 *  are guaranteed by the code order inside one process, the others
 *  by wait.
 *  - setbuf (stdout, NULL): stdout unbuffered, otherwise with stdout
 *    redirected the messages printed before a fork (e.g., "P1")
 *    would be duplicated in the children.
 *  - Compiling with -DRANDOM_DELAY each process sleeps a random time
 *    (0-2 s) before printing, to verify that the precedences are
 *    respected for different execution orders.
 *  - P7 waits for P5 with "while (wait (NULL) != pid)": the loop may
 *    also collect the termination of the process P3-P8 (child of
 *    P1); this is not an error: that process has terminated, so P8
 *    has been executed. In that case the final wait of P1 returns -1
 *    immediately (no more children) and P9 is printed correctly.
 *    Version B handles this case explicitly.
 */

#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <unistd.h>

#ifdef RANDOM_DELAY
#include <time.h>
#define DELAY() (srand (getpid () ^ time (NULL)), sleep (rand () % 3))
#else
#define DELAY()
#endif

void pLeft (void);
void pRight (void);

int
main (void)
{
  pid_t pid;

  setbuf (stdout, NULL);
  fprintf (stdout, "P1 (pid=%d)\n", getpid());
  pid = fork();
  if (pid == 0) {
    DELAY ();
    pRight ();
    exit (0);
  } else {
    DELAY ();
    pLeft ();
    wait (NULL);
    fprintf (stdout, "P9 (pid=%d)\n", getpid());
    return (0);
  }
}

void
pLeft (void) {
  pid_t pid;

  fprintf (stdout, "P2 (pid=%d)\n", getpid());
  pid = fork();
  if (pid == 0) {
    DELAY ();
    fprintf (stdout, "P5 (pid=%d)\n", getpid());
    exit (0);
  } else {
    DELAY ();
    fprintf (stdout, "P4 (pid=%d)\n", getpid());
    while (wait (NULL) != pid);
    fprintf (stdout, "P7 (pid=%d)\n", getpid());
    return;
  }
}

void
pRight (void) {
  pid_t pid;

  fprintf (stdout, "P3 (pid=%d)\n", getpid());
  pid = fork();
  if (pid == 0) {
    DELAY ();
    fprintf (stdout, "P6 (pid=%d)\n", getpid());
    exit (0);
  } else {
    DELAY ();
    wait (NULL);
    fprintf (stdout, "P8 (pid=%d)\n", getpid());
    exit (0);
  }
}
