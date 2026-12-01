/*
 *  Exercise 01 - code D
 *  Illustrates system call fork (see e01.txt for the solution).
 *
 *  Note: printf writes into the stdio buffer of the process.
 *  - On a terminal stdout is line-buffered: each line ending with
 *    '\n' is written immediately.
 *  - If stdout is redirected to a file or a pipe (e.g., ./e01d | cat)
 *    it is fully buffered: lines printed BEFORE a fork are still in
 *    the buffer, are copied in the child and printed twice.
 *  Compare the two outputs: ./e01d   and   ./e01d | cat
 *  (setbuf (stdout, NULL) or fflush (stdout) before each fork avoid
 *  the difference).
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int
main (
  int argc,
  char *argv[]
  )
{
  int i;

  for (i=2; i>=1; i--) {
    if (!fork())
      printf ("%d\n", -i);
    else 
     printf ("%d\n", i);
  }
  return (0);
}
