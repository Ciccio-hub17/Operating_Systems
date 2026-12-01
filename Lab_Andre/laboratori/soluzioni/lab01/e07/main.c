/*
 *  Exercise 07 (optional) - main.c
 *
 *  Usage: ./mycp [-s] sourceFile destFile
 *  -s: copy with the POSIX system calls (copySyscall),
 *  otherwise with the ANSI C functions (copyStdio).
 */

#include <stdio.h>
#include <string.h>
#include "copy.h"

int main (int argc, char **argv) {
  int sys = 0, first = 1, ret;

  if (argc == 4 && strcmp (argv[1], "-s") == 0) {
    sys = 1;
    first = 2;
  } else if (argc != 3) {
    fprintf (stderr, "Usage: %s [-s] sourceFile destFile\n", argv[0]);
    return (1);
  }

  if (sys)
    ret = copySyscall (argv[first], argv[first+1]);
  else
    ret = copyStdio (argv[first], argv[first+1]);

  if (ret != 0) {
    fprintf (stderr, "%s: copy of %s failed\n", argv[0], argv[first]);
    return (1);
  }
  return (0);
}
