/*
 *  Producer (sender) and consumer (receiver) communicating
 *  through a pipe.
 *  Version A: fixed-size messages (N bytes each).
 *  Each message contains the sender PID (8 characters) followed by
 *  the string. Since N <= PIPE_BUF, each write is atomic.
 *  No signals are needed: read on an empty pipe is blocking.
 */

#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define N 132                 /* message size (<= PIPE_BUF) */
#define L (N-8-1)             /* max string length */

static void sender (pid_t, int *);
static void receiver (int *);

int
main (void) {
  int fd[2];
  pid_t receiverPid, senderPid;

  if (pipe (fd) == -1) {
    perror ("pipe");
    return (1);
  }

  receiverPid = fork ();
  if (receiverPid < 0) {
    perror ("fork");
    return (1);
  }
  if (receiverPid == 0) {
    receiver (fd);            /* never returns */
  }

  senderPid = fork ();
  if (senderPid < 0) {
    perror ("fork");
    return (1);
  }
  if (senderPid == 0) {
    sender (receiverPid, fd); /* never returns */
  }

  /* The father does not use the pipe: close both ends, otherwise
     the receiver would never see end-of-file */
  close (fd[0]);
  close (fd[1]);

  fprintf (stdout, "Sender   PID %d\n", (int) senderPid);
  fprintf (stdout, "Receiver PID %d\n", (int) receiverPid);
  fflush (stdout);

  wait (NULL);
  wait (NULL);

  return (0);
}

static void
sender (pid_t receiverPid, int *fd) {
  char line[L+1], msg[N];
  int end;

  close (fd[0]);

  do {
    fprintf (stdout, "SENDER (receiverPid=%d): ", (int) receiverPid);
    fflush (stdout);
    /* At most L characters; at EOF behave as if "end" was read */
    if (scanf ("%120s", line) != 1) {
      strcpy (line, "end");
    }
    end = (strcmp (line, "end") == 0);

    memset (msg, 0, N);       /* no uninitialized bytes on the pipe */
    snprintf (msg, N, "%08d%s", (int) getpid (), line);
    if (write (fd[1], msg, N) != N) {
      perror ("write");
      exit (1);
    }

    sleep (1);                /* only to print the prompt after the
                                 receiver output: not needed for
                                 synchronization */
  } while (!end);

  close (fd[1]);
  exit (0);
}

static void
receiver (int *fd) {
  char line[L+1], msg[N];
  int senderPid, i;
  ssize_t n;

  close (fd[1]);

  while (1) {
    n = read (fd[0], msg, N);
    if (n <= 0) {             /* EOF (sender terminated) or error */
      break;
    }
    if (n != N || sscanf (msg, "%8d%120s", &senderPid, line) != 2) {
      fprintf (stderr, "Wrong message\n");
      break;
    }
    if (strcmp (line, "end") == 0)
      break;

    for (i=0; line[i] != '\0'; i++) {
      line[i] = toupper ((unsigned char) line[i]);
    }
    fprintf (stdout, "RECEIVER (senderPid=%d): %s\n", senderPid, line);
    fflush (stdout);
  }

  close (fd[0]);
  exit (0);
}
