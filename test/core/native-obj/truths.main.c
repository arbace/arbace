#include <stdio.h>
typedef unsigned long ul;
int less(int, int), most(int, int), twice(int, int), narrow(long, long), both(int, int), none(int, int), any(int, int), nor(int, int), ways(int, int, const char *), two(int), full(int), same(int), below(int), bits(ul), cond(int, int), zero(int, int);
long wide(long, long); ul sign(int, unsigned); _Bool kept(_Bool, int);
int main(void) { static const int v[] = { -2147483647 - 1, -7, -1, 0, 1, 2, 3, 4, 5, 6, 9, 2147483647 }; const int n = sizeof v / sizeof *v;
  for (int i = 0; i < n; i++) { for (int j = 0; j < n; j++) { int a = v[i], b = v[j]; long s = a + ((long)b << 32);
      printf("%d%d%d%ld%d%lu%d%d%d%d%d%d ", less(a, b), most(a, b), twice(a, b), wide(s, a), narrow(s, a), sign(a, b), both(a, b), none(a, b), any(a, b), nor(a, b), cond(a, b), zero(a, b));
      printf("%d %d %d\n", ways(a, b, 0), ways(a, b, "x"), kept(a, b)); }
    printf("%d%d%d%d%d\n", two(v[i]), full(v[i]), same(v[i]), below(v[i]), bits((ul)(unsigned)v[i] + (1ul << 40))); }
  return 0; }
