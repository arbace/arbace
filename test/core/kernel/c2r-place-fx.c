/* A place reached through another place keeps its effects (doc/core/SPEC.md §15.25): `m[i++][0]--` reads and writes one element, and
   the outer index steps once. c2r's decayed row lost the mark of the effect, so an update evaluated the place twice (gcc 15.2's
   answers; `dec 2` then an index out of bounds), and dropped an unused element with its call. Rows: an update's outer index stepped,
   by a call, by a pointer, through a member, in three dimensions, of a vector's lane and a bit-field; a value and an address of such
   an element; one unused, a returned structure's too. No `v[nx()][1] += 10` of a vector's lane: gcc 15.2 itself calls nx twice there
   (-O0 and -O2), ci and the Rust once. Control place-fx. Arbace's own, EPL-1.0.
   c2r-run: equal */
#include <stdio.h>

typedef int v4 __attribute__((vector_size(16)));
struct in { int v[2]; };
struct s { struct in in[3]; int tail; };
struct bf { unsigned a : 3, b : 5; };

static int n;
static int nx(void) { return n++; }
static int m[4][3];
static int g3[2][3][2];

static struct in mk(int a) { n += 2; return (struct in) {{a, a + 1}}; }

static void fill(void) {
  int k = 1;
  n = 0;
  for (int i = 0; i < 4; i++) for (int j = 0; j < 3; j++) m[i][j] = k++;
  for (int i = 0; i < 2; i++) for (int j = 0; j < 3; j++) for (int l = 0; l < 2; l++) g3[i][j][l] = k++;
}

static void show(const char *what, int i) {
  int h = 0, t = 0;
  for (int a = 0; a < 4; a++) for (int b = 0; b < 3; b++) h = h * 31 + m[a][b];
  for (int a = 0; a < 2; a++) for (int b = 0; b < 3; b++) for (int c = 0; c < 2; c++) t = t * 31 + g3[a][b][c];
  printf("%s %d %d %d %d\n", what, i, n, h, t);
  fill();
}

static int through(int (*p)[3], int i, int j) {        /* the reviewer's v10 */
  p[i][j++] += 5; p[i++][0]--; *(*(p + 1) + 2) = 9; (*p)[j]++; **p *= 3; p[1][j - 1] ^= p[i - 1][j];
  return i * 10 + j;
}

int main(void) {
  int i = 0, r;
  fill();
  m[i++][0]--; show("dec", i);
  i = 0; r = m[i++][0]--; show("dec value", i * 100 + r);
  i = 0; r = ++m[i++][1]; show("inc value", i * 100 + r);
  i = 0; m[i++][0] += 1; show("add", i);
  i = 3; r = (m[--i][2] <<= 2); show("shl value", i * 100 + r);
  m[nx()][1]++; show("call", 0);
  r = m[nx()][1]; show("value", r);
  int *p = &m[nx()][1]; *p = 40; show("address", *p);
  i = 0; m[i++][nx()] *= 3; show("both", i);
  i = 0; g3[i++][2][1]--; show("three, outer", i);
  i = 0; g3[1][i++][1] -= 2; show("three, middle", i);
  i = 0; int j = 0, k = 0; g3[i++][j++][k++] ^= 5; show("three, all", i * 100 + j * 10 + k);
  int (*pp)[3] = m; (*pp++)[2]++; show("pointer", (int) (pp - m));
  pp = m + 2; (*--pp)[0] += 7; show("pointer before", (int) (pp - m));
  pp = m; pp++[0][1]--; show("pointer, indexed", (int) (pp - m));
  m[nx()][1]; (void) g3[nx()][1][0]; show("unused", 0);
  int l[3][2] = {{1, 2}, {3, 4}, {5, 6}}; l[nx()][0]; (void) l[nx()][1]; show("unused, a local's", 0);
  r = (m[nx()][2], mk(3).v[1]); mk(1).v[1]; (void) mk(2).v[0]; show("unused, returned", r);
  struct s s = {{{{1, 2}}, {{3, 4}}, {{5, 6}}}, 7}, *q = &s;
  s.in[nx()].v[1]++; s.in[nx()].v[0] -= 9; q->in[nx()].v[1] *= 2; (q++)->in[1].v[1]--;
  printf("members %d %d %d %d %d %d %d %d\n", s.in[0].v[0], s.in[0].v[1], s.in[1].v[0], s.in[1].v[1], s.in[2].v[0], s.in[2].v[1], (int) (q - &s), n);
  n = 0;
  v4 v[2] = {{1, 2, 3, 4}, {5, 6, 7, 8}}, *w = v;
  i = 0; v[i++][2]++; v[nx()][1]++; (*w++)[3]--;
  printf("lanes %d %d %d %d %d %d %d\n", v[0][1], v[0][2], v[0][3], v[1][2], i, n, (int) (w - v));
  struct bf b[2][2] = {0};
  n = 0; i = 0; b[i++][1].a--; b[nx()][1].b += 3; b[1][i++].b |= 4;
  printf("bits %d %d %d %d %d\n", b[0][1].a, b[0][1].b, b[1][1].b, i, n);
  volatile int vm[2][2] = {{1, 2}, {3, 4}};
  i = 0; vm[i++][1]--; vm[nx()][0] += 2;
  printf("volatile %d %d %d %d %d\n", vm[0][1], vm[1][0], i, n, vm[0][0]);
  int t[2][3] = {{1, 2, 3}, {4, 5, 6}};
  r = through(t, 0, 1);
  printf("%d %d %d %d %d %d %d\n", r, t[0][0], t[0][1], t[0][2], t[1][0], t[1][1], t[1][2]);
  return 0;
}
