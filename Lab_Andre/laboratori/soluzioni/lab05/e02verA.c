/*
 *  Exercise 02 - version A
 *  Parallel program with NO parallelism
 *  (pthread_join just after pthread_create): each thread
 *  is waited for before creating the next one
 */

#include <stdlib.h>
#include <stdio.h>
#include <pthread.h>

#define MAXPATH 256

/*
 *  Read a file: first line = number of values, then the values.
 *  Returns the vector (to be freed by the caller), NULL on error.
 */
static int *read_file (const char *filename, int *size) {
  int *vett;
  int s, i;
  FILE *fp;

  fp = fopen (filename, "r");
  if (fp == NULL) {
    fprintf (stderr, "Cannot open %s\n", filename);
    return NULL;
  }
  if (fscanf (fp, "%d", &s) != 1 || s < 0) {
    fprintf (stderr, "Wrong header in %s\n", filename);
    fclose (fp);
    return NULL;
  }
  vett = (int *) malloc ((s > 0 ? s : 1) * sizeof (int));
  if (vett == NULL) {
    fclose (fp);
    return NULL;
  }
  /* Never read more than s values (no overflow if the file is wrong) */
  for (i=0; i<s && fscanf (fp, "%d", &vett[i]) == 1; i++)
    ;
  if (i < s) {
    fprintf (stderr, "%s: expected %d values, found %d\n", filename, s, i);
  }
  *size = i;
  fclose (fp);

  return vett;
}

/*
 *  O(n^2) exchange sort: at step i, v[0..i-1] is sorted and
 *  v[i] is inserted in place through exchanges
 */
static void sort (int *vett, int size) {
  int i, j, temp;

  for (i=0; i<size; i++) {
    for (j=0; j<i; j++) {
      if (vett[i] < vett[j]) {
        temp = vett[i];
        vett[i] = vett[j];
        vett[j] = temp;
      }
    }
  }

  return;
}

static int write_file (const int *vett, int size, const char *filename) {
  int i;
  FILE *fp;

  printf ("write %s\n", filename);
  fp = fopen (filename, "w");
  if (fp == NULL) {
    fprintf (stderr, "Cannot create %s\n", filename);
    return -1;
  }
  for (i=0; i<size; i++) {
    fprintf (fp, "%d\n", vett[i]);
  }
  fclose (fp);

  return 0;
}

typedef struct threadargs_s {
  char filein[MAXPATH];
  char fileout[MAXPATH];
} threadargs_t;

static void *tf (void *arg) {
  threadargs_t *thargs = (threadargs_t *) arg;
  int *vett, size;

  vett = read_file (thargs->filein, &size);
  if (vett != NULL) {
    sort (vett, size);
    write_file (vett, size, thargs->fileout);
    free (vett);
  }

  return NULL;
}

int main (int argc, char **argv) {
  pthread_t *threadID;
  threadargs_t *ta;
  int i, nt;

  if (argc != 4 || (nt = atoi (argv[1])) <= 0) {
    fprintf (stderr, "Run it as: %s n strA strB (n > 0)\n", argv[0]);
    return 1;
  }

  threadID = (pthread_t *) malloc (nt * sizeof (pthread_t));
  ta = (threadargs_t *) malloc (nt * sizeof (threadargs_t));
  if (threadID == NULL || ta == NULL) {
    fprintf (stderr, "Allocation Error.\n");
    return 1;
  }

  for (i=0; i<nt; i++) {
    /* Never use the same buffer as source and destination of sprintf */
    snprintf (ta[i].filein, MAXPATH, "%s%d.txt", argv[2], i+1);
    snprintf (ta[i].fileout, MAXPATH, "%s%d.txt", argv[3], i+1);
    if (pthread_create (&threadID[i], NULL, tf, &ta[i]) != 0) {
      fprintf (stderr, "Thread creation error.\n");
      return 1;
    }

    /* Wrong position for JOIN !!! */
    pthread_join (threadID[i], NULL);
  }

  free (ta);
  free (threadID);

  return 0;
}
