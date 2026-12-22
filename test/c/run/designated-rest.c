/* ci-run verdict: exit 0. The elements after a designator with a path go on with the subobject after the designated one (queue 874,
   after-tag 236; C23 6.7.11p18), an array's size counted so; a designated aggregate without braces takes as many as it has. */
#include <stdlib.h>
#define CHECK(x) do { if (!(x)) abort (); } while (0)
struct in { int x, y; };
struct out { struct in lo, hi; int z; };
struct arr { struct in a[4]; int z; };
struct anon { struct { int p, q; }; union { int u; char c; }; int r; };
struct deep { int x; struct { int p[2]; } q; };
struct bits { char s[4]; int b : 3, c : 4; int d; };
struct deep v[] = { [0].q.p[1] = 1, 2, 3, 4, [1].q = 5, 6, 7 };
int m[][3] = { [0][2] = 1, 2, [2][0] = 3, 4, 5, 6 };
struct deep r[] = { [0 ... 3].q.p[0] = 1, 2, 3 };
static struct in mk (int a, int b) { return (struct in) { .y = b, .x = a }; }
static int n;
static int next (void) { return ++n; }

int
main (void)
{
  struct out w = { .lo.x = 1, 9, .z = 5 };
  CHECK (w.lo.x == 1 && w.lo.y == 9 && w.hi.x == 0 && w.hi.y == 0 && w.z == 5);
  struct out w2 = { .lo.y = 1, .lo.x = 2, 3, { 4, 5 }, 6 };
  CHECK (w2.lo.x == 2 && w2.lo.y == 3 && w2.hi.x == 4 && w2.hi.y == 5 && w2.z == 6);
  struct out w3 = { .lo = 1, 2, 3 };
  CHECK (w3.lo.y == 2 && w3.hi.x == 3 && w3.hi.y == 0);
  struct arr s = { .a[0 ... 2].x = 1, 9, 5 };
  CHECK (s.a[0].y == 0 && s.a[1].x == 1 && s.a[2].x == 1 && s.a[2].y == 9 && s.a[3].x == 5 && s.z == 0);
  struct anon a = { .p = 1, 2, 3, 4 };
  CHECK (a.p == 1 && a.q == 2 && a.u == 3 && a.r == 4);
  struct { struct anon a; int t; } b = { .a.p = 1, 2, 3, 4, 5 }, b2 = { .a.u = 7, 8, 9 };
  CHECK (b.a.q == 2 && b.a.u == 3 && b.a.r == 4 && b.t == 5 && b2.a.r == 8 && b2.t == 9);
  struct { struct bits s; int e; } c = { .s.s = "ab", 2, 5, 6, 7 }, c2 = { .s.s[1] = 1, 2, 3, 1, 5, 6, 7 }, c3 = { .s.b = 2, 5, 6, 7 };
  CHECK (c.s.s[1] == 'b' && c.s.b == 2 && c.s.c == 5 && c.s.d == 6 && c.e == 7);
  CHECK (c2.s.s[3] == 3 && c2.s.b == 1 && c2.s.c == 5 && c2.s.d == 6 && c2.e == 7);
  CHECK (c3.s.c == 5 && c3.s.d == 6 && c3.e == 7);
  CHECK (sizeof v / sizeof *v == 3 && v[1].x == 2 && v[1].q.p[0] == 5 && v[1].q.p[1] == 6 && v[2].x == 7);
  CHECK (sizeof m / sizeof *m == 4 && m[1][0] == 2 && m[2][2] == 5 && m[3][0] == 6);
  CHECK (sizeof r / sizeof *r == 5 && r[2].q.p[0] == 1 && r[2].q.p[1] == 0 && r[3].q.p[1] == 2 && r[4].x == 3);
  struct in i = { 1, 2 }, *p = &i;
  struct in e[] = { i, *p, 3, 4, mk (7, 8), 5 };
  CHECK (sizeof e / sizeof *e == 5 && e[1].y == 2 && e[2].y == 4 && e[3].y == 8 && e[4].x == 5);
  struct in f[] = { [1].y = next (), next (), next () };
  CHECK (n == 3 && sizeof f / sizeof *f == 3 && f[1].y == 1 && f[2].x == 2 && f[2].y == 3);
  return 0;
}
