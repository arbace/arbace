/* object-plain-truth.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
int find(int), gone(int), orders(double, double), twice(int, int), two(int); unsigned long held(void *, char *);
struct chain { struct chain *next; void *held; int (*rows)[4]; char **names; }; int casts(struct chain *); struct chain *next_of(struct chain *);
int main(void) {
  double v[] = { 1, 2, __builtin_nan(""), -0.0, 0.0 };
  for (int i = 0; i < 5; i++) printf("%d %d %d %d\n", find(i), gone(i & 1), two(i), twice(i, 2));
  for (int i = 0; i < 5; i++) for (int j = 0; j < 5; j++) printf("%d ", orders(v[i], v[j]));
  char a[] = "x", e[] = "";
  printf("\n%lu %lu %lu %lu\n", held(a, a), held(0, 0), held(a, e), held(0, a));
  struct chain c = { &c, 0, 0, 0 };
  printf("%d ", next_of(&c) == &c);
  printf("%d %d %d\n", casts(&c), next_of(&c) == 0, next_of(0) == 0);
  return 0;
}
