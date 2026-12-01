/*
 *  Exercise 05 - part 04 - version A
 *  Copy a file with the ANSI C functions fread / fwrite.
 *
 *  Usage: ./e05p04verA sourceFile destFile
 *
 *  fread returns the number of elements actually read (the last
 *  block may be shorter than the buffer): exactly that number of
 *  elements is written. Works for both text and binary files.
 */

#include <stdio.h>
#include <stdlib.h>

#define N 1024

int main (int argc, char **argv) {
  FILE *fs, *fd;
  char buffer[N];
  size_t n;

  if (argc != 3) {
    fprintf (stderr, "Usage: %s sourceFile destFile\n", argv[0]);
    return (1);
  }

  fs = fopen (argv[1], "rb");
  if (fs == NULL) {
    fprintf (stderr, "Cannot open file %s\n", argv[1]);
    return (1);
  }
  fd = fopen (argv[2], "wb");
  if (fd == NULL) {
    fprintf (stderr, "Cannot create file %s\n", argv[2]);
    return (1);
  }

  while ((n = fread (buffer, 1, sizeof (buffer), fs)) > 0) {
    if (fwrite (buffer, 1, n, fd) != n) {
      fprintf (stderr, "Error writing file %s\n", argv[2]);
      return (1);
    }
  }

  fclose (fs);
  fclose (fd);

  return (0);
}
