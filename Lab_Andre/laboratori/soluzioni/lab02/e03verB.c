/*
 *  Exercise 03 - version B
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
 *  - The first wait in pLeft may return either P5 (the child of P2)
 *    or the process P3-P8 (child of P1): the returned PID tells
 *    which one terminated, and the program waits again if needed.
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

pid_t pLeft (void);
void pRight (void);

int
main (void)
{
  pid_t pid, pidTmp;

  setbuf (stdout, NULL);
  fprintf (stdout, "P1 (pid=%d)\n", getpid());
  pid = fork();
  if (pid == 0) {
    DELAY ();
    pRight ();
    exit (0);
  } else {
    DELAY ();
    pidTmp = pLeft ();
    // Check whether pLeft got the exit from P8
    if (pidTmp!=pid) {
       // Exit from P8 still to catch
       pidTmp = wait (NULL);
       fprintf (stdout, "pid=%d return from wait pid=%d\n",
         getpid(), pidTmp);
    }
    fprintf (stdout, "P9 (pid=%d)\n", getpid());
    return (0);
  }
}

pid_t
pLeft (void) {
  pid_t pid, pidRet, pidTmp;

  fprintf (stdout, "P2 (pid=%d)\n", getpid());
  pid = fork();
  if (pid == 0) {
    DELAY ();
    fprintf (stdout, "P5 (pid=%d)\n", getpid());
    exit (0);
  } else {
    fprintf (stdout, "P4 (pid=%d)\n", getpid());
    DELAY ();
    // Wait once
    pidRet = wait (NULL);
    fprintf (stdout, "pid=%d return from wait pid=%d\n",
      getpid(), pidRet);
    // IFF P5 go on, IFF P8 wait again 
    if (pidRet != pid) {
      pidTmp = wait (NULL);
      fprintf (stdout, "pid=%d return from wait pid=%d\n",
        getpid(), pidTmp);
    } 
    fprintf (stdout, "P7 (pid=%d)\n", getpid());
    return (pidRet);
  }
}

void
pRight (void) {
  pid_t pid, pidTmp;

  DELAY ();
  fprintf (stdout, "P3 (pid=%d)\n", getpid());
  pid = fork();
  if (pid == 0) {
    DELAY ();
    fprintf (stdout, "P6 (pid=%d)\n", getpid());
    exit (0);
  } else {
    DELAY ();
    pidTmp = wait (NULL);
    fprintf (stdout, "pid=%d return from wait pid=%d\n",
      getpid(), pidTmp);
    fprintf (stdout, "P8 (pid=%d)\n", getpid());
    exit (0);
  }
}
