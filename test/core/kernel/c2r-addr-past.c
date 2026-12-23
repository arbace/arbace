/* c2r-run: equal
   The address one past an array's last element, `&a[n]`: C's own (6.5.3.2), out of bounds as a Rust index (core-diff-1223,
   SPEC §47): constant and computed, a local's, a static's, a member's, a row's, one a static's initializer holds. Control
   addr-past. */
#include <stdio.h>
static int g[3] = {1, 2, 3};
static int *const end = &g[3];
struct s { int k; int a[4]; };
static struct s z = {1, {1, 2, 3, 4}};

static int sum(int n) {
  int v[3] = {4, 5, 6}, t = 0;
  for (int *p = &v[n]; p != v;) t = t * 10 + *--p;
  for (int *q = &v[3]; q > v;) t += *--q;
  return t;
}

static int members(struct s *w, int n) {
  int *b = &w->a[n], *e = &w->a[4], t = 0;
  while (b != w->a) t = t * 2 + *--b;
  return t * 10 + (int)(e - w->a);
}

int main(void) {
  int m[2][3] = {{1, 2, 3}, {4, 5, 6}}, t = 0, i = 2;
  printf("%d %d\n", sum(3), members(&z, 4));
  for (int *p = &m[1][0], *e = &m[1][3]; p < e; p++) t += *p;
  for (int (*r)[3] = &m[2]; r-- > m;) t = t * 2 + (*r)[0];
  int *f = &g[i++ + 1];
  printf("%d %d %d %d\n", t, i, (int)(f - g), (int)(end - g));
  return 0;
}
