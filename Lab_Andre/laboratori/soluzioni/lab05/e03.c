/*
 *  Exercise 03
 *  Each thread reads and sorts one file; the main thread, after
 *  each termination (pthread_join, in creation order), merges the
 *  new sorted sequence with the ones merged so far.
 *  Finally it writes everything on a single output file.
 *
 *  Note: pthread_join waits for a *specific* thread; "wait for the
 *  first thread that terminates" requires synchronization
 *  (mutex + condition variable, or semaphores).
 */

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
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
  int *vett;     /* sorted data: written ONLY by the "owner" thread */
  int size;
  int error;
} threadargs_t;

static void *tf (void *arg) {
  threadargs_t *ta = (threadargs_t *) arg;

  ta->vett = read_file (ta->filein, &ta->size);
  if (ta->vett == NULL) {
    ta->error = 1;
    return NULL;
  }
  sort (ta->vett, ta->size);

  return NULL;
}

/* Merge v1[0..n1-1] and v2[0..n2-1] into vm; returns n1+n2 */
static int merge (const int *v1, const int *v2, int *vm, int n1, int n2) {
  int i = 0, j = 0, k = 0;

  while (i < n1 && j < n2) {
    if (v1[i] <= v2[j])
      vm[k++] = v1[i++];
    else
      vm[k++] = v2[j++];
  }
  while (i < n1) vm[k++] = v1[i++];
  while (j < n2) vm[k++] = v2[j++];

  return k;
}

int main (int argc, char **argv) {
  pthread_t *threadID;
  threadargs_t *ta;
  int i, nt, size_merge = 0;
  int *vmerge = NULL, *vtmp;

  if (argc != 4 || (nt = atoi (argv[1])) <= 0) {
    fprintf (stderr, "Run it as: %s n strA fileOut (n > 0)\n", argv[0]);
    return 1;
  }

  threadID = (pthread_t *) malloc (nt * sizeof (pthread_t));
  ta = (threadargs_t *) calloc (nt, sizeof (threadargs_t));
  if (threadID == NULL || ta == NULL) {
    fprintf (stderr, "Allocation Error.\n");
    return 1;
  }

  for (i=0; i<nt; i++) {
    snprintf (ta[i].filein, MAXPATH, "%s%d.txt", argv[2], i+1);
    if (pthread_create (&threadID[i], NULL, tf, &ta[i]) != 0) {
      fprintf (stderr, "Thread creation error.\n");
      return 1;
    }
  }

  for (i=0; i<nt; i++) {
    pthread_join (threadID[i], NULL);
    /* After the join the data of thread i are visible and stable */
    if (ta[i].error) {
      fprintf (stderr, "Thread %d failed: file skipped.\n", i);
      continue;
    }
    vtmp = (int *) malloc ((size_merge + ta[i].size + 1) * sizeof (int));
    if (vtmp == NULL) {
      fprintf (stderr, "Allocation Error.\n");
      return 1;
    }
    size_merge = merge (vmerge, ta[i].vett, vtmp, size_merge, ta[i].size);
    free (vmerge);
    free (ta[i].vett);
    vmerge = vtmp;
    printf ("step %d: %d values merged\n", i, size_merge);
  }

  write_file (vmerge, size_merge, argv[3]);

  free (vmerge);
  free (ta);
  free (threadID);

  return 0;
}
