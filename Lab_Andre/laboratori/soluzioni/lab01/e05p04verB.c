/*
 *  Exercise 05 - part 04 - version B
 *  Copy a file with the POSIX system calls open / read / write /
 *  close.
 *
 *  Usage: ./e05p04verB sourceFile destFile
 *
 *  - read returns the number of bytes actually read (0 at end of
 *    file, -1 on error)
 *  - write may write fewer bytes than requested: the loop writes the
 *    remaining ones
 *  - the destination file is created (or truncated) with permissions
 *    0666, filtered by the umask of the process.
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>

#define N 1024

int main (int argc, char **argv) {
  char buffer[N];
  int fds, fdd;
  ssize_t nr, nw, done;

  if (argc != 3) {
    fprintf (stderr, "Usage: %s sourceFile destFile\n", argv[0]);
    return (1);
  }

  fds = open (argv[1], O_RDONLY);
  if (fds == -1) {
    fprintf (stderr, "Cannot open file %s\n", argv[1]);
    return (1);
  }
  fdd = open (argv[2], O_WRONLY | O_CREAT | O_TRUNC, 0666);
  if (fdd == -1) {
    fprintf (stderr, "Cannot create file %s\n", argv[2]);
    return (1);
  }

  while ((nr = read (fds, buffer, N)) > 0) {
    for (done = 0; done < nr; done += nw) {
      nw = write (fdd, buffer + done, nr - done);
      if (nw == -1) {
        fprintf (stderr, "Error writing file %s\n", argv[2]);
        return (1);
      }
    }
  }
  if (nr == -1) {
    fprintf (stderr, "Error reading file %s\n", argv[1]);
    return (1);
  }

  close (fds);
  close (fdd);

  return (0);
}
