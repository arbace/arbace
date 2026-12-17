/* K2's c2r, initializers and compound literals (arbace.kernel.c2r; doc/core/SPEC.md §15.3): C's initializer lists as ci's
   builder fills them (designators, a path of them and an index's, braces elided, a later initializer of a member replacing
   the earlier, the rest zero: 20050613-1, pr98366); compound literals (C23 6.5.2.5) read as values (a struct returned or
   assigned: 20020206-1, pr22141-2, pr82524) and as objects of the enclosing block (an address kept, an array decayed, a member
   written: pr98366); a struct ending in a flexible or a zero-length array member (20050613-1, zerolen-1); a declaration
   defining its struct for several declarators (980506-2). Arbace's own, EPL-1.0. */
#include <stdio.h>
#include <string.h>

struct A { int i, j, k, l; };
struct B { struct A a; int r[1]; };
struct D { struct A a; int r[]; };
struct Z { unsigned char n[1]; char z[0]; };
union U { char c[4]; struct Z u; };
struct Bits { int a, b, c : 7, d : 8, e : 17; };
struct Pair { int x, y; };

static struct Pair mk(int x, int y) { return (struct Pair) { .y = y, .x = x }; }
static int sum4(const int *p) { return p[0] + p[1] + p[2] + p[3]; }
static int note(int x) { printf("note %d\n", x); return x; }

int main(void) {
  struct B b = { .a.j = 5 };
  struct D d = { .a.k = 6 };
  struct A m[3] = { 1, 2, 3, 4, [2].l = 9, [1] = { .j = 7 } };
  int arr[6] = { [4] = 4, 1, [1] = 2, [0 ... 1] = 3 };
  struct Pair pr = { .y = 1, .x = 2, .y = 3 };
  union U un = { .u = { { 1 } } }, uz;
  printf("desig %d %d %d %d %d %d\n", b.a.i, b.a.j, b.r[0], d.a.k, d.a.j, (int) sizeof d);
  printf("elide %d %d %d %d %d %d\n", m[0].l, m[1].i, m[1].j, m[2].l, m[2].i, (int) sizeof m);
  printf("arr %d %d %d %d %d %d pair %d %d\n", arr[0], arr[1], arr[2], arr[3], arr[4], arr[5], pr.x, pr.y);
  uz.c[0] = 2; uz.c[1] = 7;
  printf("zero %d %d %d %d\n", un.u.n[0], uz.u.n[0], uz.u.z[0], (int) sizeof (struct Z));

  struct Pair q = mk(4, 5), *pp = &(struct Pair) { note(6), 7 };
  int *ip = (int[]) { 1, 2, 3, 4 };
  pp->y += 10;
  ip[2] = 30;
  printf("lit %d %d %d %d %d %d\n", q.x, q.y, pp->x, pp->y, sum4(ip), sum4((int[4]) { [3] = 8 }));
  q = (struct Pair) { note(8) };
  struct Bits f[1] = { { 0, 3, 4, 2, 0 } };
  printf("bits %d %d %d\n", q.x, q.y, memcmp(f, (struct Bits[]) { { .b = 3, .c = 4, .d = 2, .e = 0 } }, sizeof f));
  for (int i = 0; i < 3; i++) { int *t = (int[2]) { i, i * i }; printf("loop %d %d\n", t[0], t[1]); }
  struct { int i; short h; } gs = { 4, 1 }, *gp = &gs;
  gp->i += gs.h;
  printf("group %d %d\n", gs.i, (int) sizeof *gp);

  return 0;
}
