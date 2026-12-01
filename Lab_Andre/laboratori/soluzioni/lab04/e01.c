/*
 *  Even numbers on standard output, odd numbers on standard error.
 *  The program stops when 0 is read (0 is not printed),
 *  at end of file, or on a non-numeric input.
 *
 *  Run it as:
 *  ./pgrm < inFile.txt > pariFile.txt 2> dispariFile.txt
 */

#include <stdio.h>
#include <stdlib.h>

int
main (
  void
  )
{
  int n;

  /* scanf returns 1 only if an integer has been read:
     this avoids an infinite loop at EOF or on wrong input */
  while (scanf ("%d", &n) == 1 && n != 0) {
    if (n%2 == 0)
      fprintf (stdout, "PARI %d\n", n);
    else
      fprintf (stderr, "DISPARI %d\n", n);
  }

  return (0);
}
