/* crossing 3: a callback. The comparator is defined returning unsigned (-1 as 4294967295); the sort takes int. */
#include <stdio.h>
#include <stdlib.h>
unsigned cmp(const void *, const void *);
int main(void) { int a[5] = {3, 1, 4, 1, 5}; qsort(a, 5, sizeof a[0], (int (*)(const void *, const void *))cmp);
  for (int i = 0; i < 5; i++) printf("%d ", a[i]); printf("\n"); return 0; }
