#include <stdio.h>
typedef __int128 wide; typedef unsigned __int128 uwide;
struct crate { int f; struct { int x[6]; } n[0]; }; struct small { int f; struct { int x[3]; } n[0]; };
struct chest { long f; struct { int x[6]; } n[0]; }; struct pair { long a; int b; struct { long x[5]; } n[0]; }; struct three { long a[3]; struct { long x[5]; } n[0]; };
struct lone { struct { long x[5]; } n[0]; }; struct holds { struct crate c; int g; }; struct tail { int n; int v[1]; };
long crates(int, struct crate, int, struct small, struct chest, struct pair, struct three, int), lone(int, struct lone, int), holds(struct holds, long, struct holds *), ask(int);
struct crate give_crate(int); struct pair give_pair(long);
long asks(int a, struct crate c, struct pair p, struct chest h, int z) { return a + 10L * c.f + 100 * p.a + 1000L * p.b + 10000 * h.f + 100000L * z; }
extern wide few, far, row[3]; extern uwide most; extern struct { char c; wide w; short s; } kept; extern unsigned long high; extern int less, more; extern long part; uwide mix(int); int trailing(struct tail *);
static void say(wide w) { printf("%lx:%lx ", (unsigned long) ((uwide) w >> 64), (unsigned long) w); }
int main(void) {
  struct crate c = { 2 }; struct small s = { 3 }; struct chest h = { 5 }; struct pair p = { 6, 7 }; struct three t = { { 8, 9, 10 } }; struct lone l; struct holds w = { { 4 }, 5 }, q;
  printf("%ld %ld %ld %ld\n", crates(1, c, 4, s, h, p, t, 11), lone(3, l, 4), holds(w, 6, &q), ask(2)); printf("%d %d %d %ld %d\n", q.c.f, q.g, give_crate(5).f, give_pair(8).a, give_pair(8).b);
  say(few); say(most); say(far); say(row[0]); say(row[1]); say(row[2]); say(kept.w); say(mix(0)); say(mix(1));
  printf("\n%d %d %lx %d %d %ld %d\n", kept.c, kept.s, high, less, more, part, trailing((struct tail *) &w)); return 0;
}
