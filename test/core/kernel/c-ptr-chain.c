/* A pointer less a number less another value, without parentheses (doc/core/SPEC.md §62): `p - 1 - q` is one chain of the reader,
   `(- p 1 q)`, whose inner step has no operator of its own, and a pointer's was taken for a plus: p + 1 - q, in silence (gcc's
   20020107-1 showed it). The run must equal ci's and gcc's; the raiser's fault ptr-chain makes it wrong again. */
#include <stdio.h>
static char buf[16];
static int nums[16] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15 };
static char *same(char *p) { return p; }
static long diff(char *p) { return p - 1 - buf; }
static long call(void) { return same(buf + 5) - 1 - buf; }
static long run(char *p, char *q, int n) { return p - n - q; }
static long wide(int *p) { return p - 3 - nums; }
static char *moved(char *p, char *q) { return p - 1 - (q - p); }
static long four(char *p, char *q) { return p - 1 - 2 - q; }
static long mixed(char *p, char *q) { return p - 1 - q - 2; }
static long plus(char *p, char *q) { return p + 1 + 2 - q; }
static long held(char *p, char *q) { return (p - 1) - (q - 2); }
static int below(char *p, char *q) { return p - 1 - 1 < q; }
static int twice(int *p) { return *(p - 1 - 2) * 10 + *(p + 1 + 2); }
static int local(int n) { int a[8] = { 10, 11, 12, 13, 14, 15, 16, 17 }; int *e = a + 7; return *(e - 1 - 2) * 100 + *(e - n - 1); }
static int text(void) { const char *s = "abcdefgh" + 7; return *(s - 1 - 2) * 1000 + s[-1 - 2]; }
static int stepped(void) { static int *const at = nums + 9 - 1 - 2; return *at; }
static long bytes(void *p, void *q) { return p - 4 - q; }
static long rows(int (*p)[4], int (*q)[4]) { return p - 1 - q; }
int main(void) {
  printf("%ld %ld %ld %ld\n", diff(buf + 5), call(), run(buf + 9, buf + 2, 3), wide(nums + 9));
  printf("%ld %ld %ld %ld\n", (long)(moved(buf + 6, buf + 9) - buf), four(buf + 9, buf + 1), mixed(buf + 9, buf + 1), plus(buf + 3, buf + 1));
  printf("%ld %d %d %d\n", held(buf + 8, buf + 5), below(buf + 5, buf + 4), below(buf + 7, buf + 4), twice(nums + 6));
  int g[6][4];
  printf("%d %d %d %ld %ld\n", local(3), text(), stepped(), bytes(buf + 12, buf + 3), rows(g + 5, g + 1));
  return 0;
}
