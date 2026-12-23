// rv-refs-go (review of refs-go-1222 step 1, finding M3): nested members &x.m.n, a member array's element, an array member decayed
// and a row of a 2-D array decayed, given to printed parameters. With CGO_REFS=1 at 0666bc742a its run is ci's: "1 17 6",
// "9 6 2 8 8", "9 8 15". The mutant giving &a[1] for a decayed array prints "9 1 7 8 8"; cgo-refs-struct.c passes it. Not in any list yet.
#include <stdio.h>
struct in { int v; };
struct mid { struct in n; int w; };
struct out { int k; struct mid m; };
struct arrs { int pad; struct in a[3]; };
static void bump(struct in *p) { p->v += 5; }
static int getv(const struct in *p) { return p->v; }
static void bumpm(struct mid *m) { bump(&m->n); m->w *= 2; }
int main(void) {
  struct out x = {1, {{2}, 3}};
  bump(&x.m.n); bump(&x.m.n); bumpm(&x.m);
  printf("%d %d %d\n", x.k, x.m.n.v, x.m.w);
  struct arrs y = {9, {{1}, {2}, {3}}};
  bump(&y.a[2]); bump(y.a);
  printf("%d %d %d %d %d\n", y.pad, y.a[0].v, y.a[1].v, y.a[2].v, getv(&y.a[2]));
  struct in m2[2][3] = {{{1}, {2}, {3}}, {{4}, {5}, {6}}};
  bump(m2[1]); bump(&m2[0][2]);
  printf("%d %d %d\n", m2[1][0].v, m2[0][2].v, getv(m2[1]) + getv(&m2[1][2]));
  return 0;
}
