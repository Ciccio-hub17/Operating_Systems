/*
 *  Producer (sender) and consumer (receiver): two "brother" processes
 *  that communicate through a file and synchronize through SIGUSR1.
 *  The sender writes its own PID in the file, so the receiver
 *  (created first, whose PID is known to the sender) learns it.
 *  The string "end" (or end-of-file on standard input) terminates
 *  both children and then the father.
 */

#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <signal.h>

#define N 132
#define NAME "tmp.txt"

static void sender (pid_t);
static void receiver (void);
static void catcher (int);

int
main (void) {
  pid_t receiverPid, senderPid;

  /* Installed before fork: both children inherit the handler */
  if (signal (SIGUSR1, catcher) == SIG_ERR) {
    fprintf (stderr, "Signal Handler Error.\n");
    return (1);
  }

  receiverPid = fork ();
  if (receiverPid < 0) {
    perror ("fork");
    return (1);
  }
  if (receiverPid == 0) {
    receiver ();          /* never returns */
  }

  senderPid = fork ();
  if (senderPid < 0) {
    perror ("fork");
    return (1);
  }
  if (senderPid == 0) {
    sender (receiverPid); /* never returns */
  }

  fprintf (stdout, "Sender   PID %d\n", (int) senderPid);
  fprintf (stdout, "Receiver PID %d\n", (int) receiverPid);
  fflush (stdout);

  wait (NULL);
  wait (NULL);
  unlink (NAME);

  return (0);
}

static void
catcher (int sig) {
  (void) sig;
  return;
}

static void
sender (pid_t receiverPid) {
  FILE *fp;
  char line[N];
  int sentMsg = 0;
  pid_t senderPid = getpid ();

  while (1) {
    fprintf (stdout, "SENDER (receiverPid=%d): ", (int) receiverPid);
    fflush (stdout);
    /* At most N-1 characters; at EOF behave as if "end" was read */
    if (scanf ("%131s", line) != 1) {
      strcpy (line, "end");
    }

    fp = fopen (NAME, "w");
    if (fp == NULL) {
      fprintf (stderr, "Error opening file: %s\n", NAME);
      exit (1);
    }
    fprintf (fp, "%d %s\n", (int) senderPid, line);
    fclose (fp);          /* data on file BEFORE signalling */

    sentMsg++;
    kill (receiverPid, SIGUSR1);
    if (strcmp (line, "end") == 0)
      break;

    pause ();             /* wait for the receiver */
  }

  exit (0);
}

static void
receiver (void) {
  FILE *fp;
  char line[N];
  int receivedMsg = 0, senderPid;
  size_t i;

  while (1) {
    pause ();             /* wait for the sender */

    fp = fopen (NAME, "r");
    if (fp == NULL) {
      fprintf (stderr, "Error opening file: %s\n", NAME);
      exit (1);
    }
    if (fscanf (fp, "%d %131s", &senderPid, line) != 2) {
      fprintf (stderr, "Error reading file: %s\n", NAME);
      exit (1);
    }
    fclose (fp);

    if (strcmp (line, "end") == 0)
      break;

    for (i=0; line[i] != '\0'; i++)
      line[i] = toupper ((unsigned char) line[i]);
    fprintf (stdout, "RECEIVER (senderPid=%d): %s\n", senderPid, line);
    fflush (stdout);
    receivedMsg++;
    sleep (1);            /* gives the sender the time to reach pause() */
    kill (senderPid, SIGUSR1);
  }

  exit (0);
}
