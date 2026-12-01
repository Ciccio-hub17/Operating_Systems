/*
 *  Producer (sender) and consumer (receiver) communicating
 *  through a pipe.
 *  Version B: variable-length messages.
 *  Protocol: each message is made of
 *    - the string length, written on exactly LEN_DIGITS characters
 *      (e.g., "0005")
 *    - the string itself (without the terminator '\0').
 *  The receiver first reads LEN_DIGITS characters, then exactly
 *  the number of characters indicated.
 *  No signals are needed: read on an empty pipe is blocking.
 */

#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define LEN_DIGITS 4
#define MAX_LEN 9999          /* max length codable on LEN_DIGITS */

static void sender (pid_t, int *);
static void receiver (int *);
static int readn (int, char *, int);
static int writen (int, const char *, int);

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

  /* The father does not use the pipe */
  close (fd[0]);
  close (fd[1]);

  fprintf (stdout, "Sender   PID %d\n", (int) senderPid);
  fprintf (stdout, "Receiver PID %d\n", (int) receiverPid);
  fflush (stdout);

  wait (NULL);
  wait (NULL);

  return (0);
}

/* read exactly n bytes (a read on a pipe may return less):
   returns n, 0 on EOF, -1 on error */
static int
readn (int fd, char *buf, int n) {
  int tot = 0, r;

  while (tot < n) {
    r = read (fd, buf+tot, n-tot);
    if (r <= 0)
      return (r);
    tot += r;
  }
  return (tot);
}

/* write exactly n bytes */
static int
writen (int fd, const char *buf, int n) {
  int tot = 0, w;

  while (tot < n) {
    w = write (fd, buf+tot, n-tot);
    if (w <= 0)
      return (-1);
    tot += w;
  }
  return (tot);
}

static void
sender (pid_t receiverPid, int *fd) {
  char *line, len[LEN_DIGITS+1];
  unsigned int n;
  int end;

  close (fd[0]);

  do {
    fprintf (stdout, "SENDER (receiverPid=%d): ", (int) receiverPid);
    fflush (stdout);
    /* %ms (POSIX): scanf allocates a buffer of the right size */
    if (scanf ("%ms", &line) != 1) {
      line = strdup ("end");  /* EOF: behave as if "end" was read */
    }
    n = (unsigned int) strlen (line);
    if (n > MAX_LEN) {
      n = MAX_LEN;            /* longer strings are truncated */
    }
    end = (strcmp (line, "end") == 0);

    snprintf (len, sizeof (len), "%0*u", LEN_DIGITS, n % (MAX_LEN+1));
    if (writen (fd[1], len, LEN_DIGITS) < 0 ||
        writen (fd[1], line, (int) n) < 0) {
      perror ("write");
      exit (1);
    }
    free (line);

    sleep (1);                /* only to print the prompt after the
                                 receiver output */
  } while (!end);

  close (fd[1]);
  exit (0);
}

static void
receiver (int *fd) {
  char len[LEN_DIGITS+1], *line;
  int n, i;

  close (fd[1]);

  while (1) {
    if (readn (fd[0], len, LEN_DIGITS) != LEN_DIGITS)
      break;                  /* EOF (sender terminated) or error */
    len[LEN_DIGITS] = '\0';
    n = atoi (len);

    line = (char *) malloc (n+1);
    if (line == NULL) {
      fprintf (stderr, "Allocation Error.\n");
      exit (1);
    }
    if (n > 0 && readn (fd[0], line, n) != n) {
      free (line);
      break;
    }
    line[n] = '\0';

    if (strcmp (line, "end") == 0) {
      free (line);
      break;
    }

    for (i=0; i<n; i++) {
      line[i] = toupper ((unsigned char) line[i]);
    }
    fprintf (stdout, "RECEIVER: %s (%d bytes)\n", line, n);
    fflush (stdout);
    free (line);
  }

  close (fd[0]);
  exit (0);
}
