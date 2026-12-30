/* K2's c2r, variable length arrays (queue 799, doc/core/SPEC.md §15.3): cstruct raises a VLA's length as its declaration's
   region, c2r prints the array as its first element's pointer into a block of c2r_rt::vla, freed when the declaration runs
   again and at every exit of the function: a VLA summed and its sizeof (fixed at the declaration though its length's
   variable changes after), a length with an effect evaluated once, a VLA in a loop (its address noted each of 2000 passes:
   freed and taken again, musl's malloc hands out some hundred blocks again and again, ci's stack two slots; never freed,
   2000: the control vla-leak), a jump back before the declaration (the
   dispatch tier, vla-dealloc-1's shape), a VLA of structs and of fixed arrays, one passed to a function, one in a recursive
   function, an early return out of a loop holding one. Arbace's own, EPL-1.0. */
#include <stdio.h>
#include <stdint.h>

struct pt { int x; short y; };

static long sum(int n) {
  int a[n];
  for (int i = 0; i < n; i++) a[i] = i * i;
  n += 5;
  long s = 0;
  for (int i = 0; i < n - 5; i++) s += a[i];
  return s * 1000 + (long) sizeof a + (long) sizeof(a) / (long) sizeof a[0];
}

static int k;
static int once(void) {
  char b[k++ + 3];
  b[0] = 'x';
  return (int) sizeof b * 10 + k;
}

static uintptr_t seen[2000];
static int nseen;
static void note(uintptr_t a) {
  for (int j = 0; j < nseen; j++) if (seen[j] == a) return;
  seen[nseen++] = a;
}

static int loop(int m) {
  int t = 0;
  for (int i = 0; i < 2000; i++) {
    int c[m + (i & 1)];
    c[0] = i;
    c[m - 1] = 2;
    note((uintptr_t) c);
    t += c[0] % 7 + c[m - 1];
  }
  return t * 10 + (nseen < 1000);
}

/* back over the array's declaration, its length going down */
static int back(void) {
  int len = 9, got = 0;
shorter:;
  short row[len];
  row[len / 2] = (short) (len * 3);
  got += row[len / 2] + (int) sizeof row;
  len -= 2;
  if (len > 2) goto shorter;
  return got;
}

static int fill(int *p, int n) { int s = 0; for (int i = 0; i < n; i++) { p[i] = i + 1; s += p[i]; } return s; }

static int structs(int n) {
  struct pt p[n];
  int g[n][3];
  for (int i = 0; i < n; i++) { p[i].x = i; p[i].y = (short) -i; g[i][0] = i; g[i][2] = 2 * i; }
  int s = 0;
  for (int i = 0; i < n; i++) s += p[i].x - p[i].y + g[i][0] + g[i][2];
  return s * 100 + (int) sizeof p + (int) sizeof g;
}

static int passed(int n) {
  int a[n];
  return fill(a, n) + a[n - 1];
}

static int rec(int d) {
  int a[d + 1];
  a[d] = d;
  if (d == 0) return 0;
  int r = rec(d - 1);
  return r + a[d] + (int) sizeof a;
}

static int early(int n) {
  for (int i = 0; i < 10; i++) {
    double v[n + i];
    v[0] = i;
    if (i == 4) return (int) v[0] + (int) sizeof v;
  }
  return -1;
}

int main(void) {
  printf("sum %ld %ld\n", sum(5), sum(1));
  k = 2;
  printf("once %d %d\n", once(), once());
  printf("loop %d\n", loop(3));
  printf("back %d\n", back());
  printf("structs %d\n", structs(4));
  printf("passed %d\n", passed(6));
  printf("rec %d\n", rec(5));
  printf("early %d\n", early(3));
  return 0;
}
