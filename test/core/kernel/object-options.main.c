/* object-options.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
int sum(int n), pick(int v);
extern int (*through)(int);
void fill(char *p, int n) { for (int i = 0; i < n; i++) p[i] = i; }
int main(void) {
  printf("%d %d", sum(5), through(6));
  for (int i = -1; i < 8; i++) printf(" %d", pick(i));
  printf("\n");
  return 0;
}
