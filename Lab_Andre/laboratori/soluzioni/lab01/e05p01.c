/*
 *  Exercise 05 - part 01
 *  Copy a file with the ANSI C I/O functions (three solutions).
 *
 *  Usage: ./e05p01 sourceFile destFile
 *  Creates destFile.1, destFile.2 and destFile.3.
 *
 *  - Solution 1: fscanf ("%c") / fprintf ("%c")
 *  - Solution 2: fgetc / fputc
 *    c MUST be an int: fgetc returns a value in [0, 255] or EOF (-1).
 *    With "char c" the byte 0xFF (frequent in binary files) would be
 *    taken for EOF (if char is signed: the copy stops) or EOF would
 *    never be recognized (if char is unsigned: infinite loop).
 *  - Solution 3: fgets / fputs
 *    Works for text files only: fputs stops at the first '\0', so
 *    the bytes 0 of a binary file (and what follows them in the same
 *    buffer) are lost.
 *  Part 03 (binary files): solutions 1 and 2 (with int c) copy a
 *  binary file correctly, solution 3 does not. Mode "b" in fopen has
 *  no effect on POSIX systems, but it is required on Windows.
 */

#include <stdio.h>
#include <stdlib.h>

#define N 1024

static void openFiles (const char *src, const char *dst, const char *suffix,
                       FILE **fs, FILE **fd) {
  char name[N];

  snprintf (name, N, "%s%s", dst, suffix);
  *fs = fopen (src, "rb");
  if (*fs == NULL) {
    fprintf (stderr, "Cannot open file %s\n", src);
    exit (1);
  }
  *fd = fopen (name, "wb");
  if (*fd == NULL) {
    fprintf (stderr, "Cannot create file %s\n", name);
    exit (1);
  }
}

int main (int argc, char **argv) {
  FILE *fs, *fd;
  char c1, buffer[N];
  int c2;

  if (argc != 3) {
    fprintf (stderr, "Usage: %s sourceFile destFile\n", argv[0]);
    return (1);
  }

  /* Solution 1 */
  openFiles (argv[1], argv[2], ".1", &fs, &fd);
  while (fscanf (fs, "%c", &c1) != EOF) {
    fprintf (fd, "%c", c1);
  }
  fclose (fs);
  fclose (fd);

  /* Solution 2 */
  openFiles (argv[1], argv[2], ".2", &fs, &fd);
  while ((c2 = fgetc (fs)) != EOF) {
    fputc (c2, fd);
  }
  fclose (fs);
  fclose (fd);

  /* Solution 3 (text files only) */
  openFiles (argv[1], argv[2], ".3", &fs, &fd);
  while (fgets (buffer, N, fs) != NULL) {
    fputs (buffer, fd);
  }
  fclose (fs);
  fclose (fd);

  return (0);
}
