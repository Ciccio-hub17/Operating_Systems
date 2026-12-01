/*
 *  Exercise 07 (optional) - copy.c
 *  Two implementations of the copy of a file:
 *  - copyStdio:   ANSI C functions fopen / fread / fwrite / fclose
 *  - copySyscall: POSIX system calls open / read / write / close
 *  Both return 0 on success, -1 on error, and work for text and
 *  binary files.
 */

#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>
#include "copy.h"

#define N 4096

int copyStdio (const char *src, const char *dst) {
  FILE *fs, *fd;
  char buffer[N];
  size_t n;
  int ret = 0;

  fs = fopen (src, "rb");
  if (fs == NULL)
    return (-1);
  fd = fopen (dst, "wb");
  if (fd == NULL) {
    fclose (fs);
    return (-1);
  }

  while ((n = fread (buffer, 1, N, fs)) > 0) {
    if (fwrite (buffer, 1, n, fd) != n) {
      ret = -1;
      break;
    }
  }
  if (ferror (fs))
    ret = -1;

  fclose (fs);
  if (fclose (fd) != 0)
    ret = -1;
  return (ret);
}

int copySyscall (const char *src, const char *dst) {
  char buffer[N];
  int fds, fdd, ret = 0;
  ssize_t nr, nw, done;

  fds = open (src, O_RDONLY);
  if (fds == -1)
    return (-1);
  fdd = open (dst, O_WRONLY | O_CREAT | O_TRUNC, 0666);
  if (fdd == -1) {
    close (fds);
    return (-1);
  }

  while ((nr = read (fds, buffer, N)) > 0) {
    for (done = 0; done < nr; done += nw) {
      nw = write (fdd, buffer + done, nr - done);
      if (nw == -1) {
        ret = -1;
        break;
      }
    }
    if (ret == -1)
      break;
  }
  if (nr == -1)
    ret = -1;

  close (fds);
  close (fdd);
  return (ret);
}
