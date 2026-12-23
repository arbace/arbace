/* A compound assignment, ++ or -- of a place reached through an effect: the effect once (C23 6.5.17.3), whatever stands between
   it and the object: an array member, a union, a row, a bit-field, a volatile object, a complex part, a vector's lane, a pointer read
   from one (doc/core/SPEC.md §15.25). Each line prints the object and how often the effect ran. Control place-fx. Arbace's own, EPL-1.0. */
#include <stdio.h>
typedef int v4 __attribute__((vector_size(16)));
struct B { unsigned f : 5, g : 11; int k; };
struct S { int arr[3]; struct B b, bs[2]; volatile int v, va[2]; volatile struct B vb; _Complex double z, zs[2]; v4 q, qs[2]; int *p, *ps[2];
           struct { int in[2][2]; }; union { int i[2]; long l; } u; char c[4]; };
static struct S s, t[2]; static int n, r, cell[4];
static struct S *next(void) { n++; return &s; }
static int row(void) { return r++ & 1; }
#define L(name, x) do { n = r = 0; int v_ = (int) (x); printf("%s %d %d %d\n", name, v_, n, r); } while (0)
/* gcc 15.2 calls next() twice for these three (-O0 and -O2; ci and the Rust once): the value alone */
#define V(name, x) printf("%s %d\n", name, (int) (x))
int main(void)
{
  s.p = cell; s.ps[1] = cell + 1; struct S *w = t;
  next()->arr[1] += 41; L("arr", s.arr[1]);
  L("arr=", next()->arr[1] += 1); L("arr++", next()->arr[1]++); L("--arr", --next()->arr[2]); L("arr=", s.arr[1]);
  L("in", next()->in[row()][1] -= 3); L("in", s.in[0][1]);
  L("un", next()->u.i[1]++); L("un", s.u.i[1]); L("un", next()->u.l |= 7); L("un", s.u.i[0]);
  L("bf", next()->b.g += 9); L("bf", s.b.g); L("bf", next()->b.f--); L("bf", s.b.f);
  L("bfs", next()->bs[1].g += 5); L("bfs", s.bs[1].g); L("bfs", ++next()->bs[row()].f); L("bfs", s.bs[0].f);
  L("vol", next()->v += 6); L("vol", next()->va[1]--); L("vol", s.va[1]); L("volbf", next()->vb.g += 3); L("volbf", s.vb.g);
  V("re", __real__ next()->z += 2.5); V("im", __imag__ next()->zs[1] -= 4); L("z", (next()->zs[row()] += 3, __real__ s.zs[0]));
  V("lane", next()->q[2] += 8); L("lanes", next()->qs[1][3]++); L("lanes", s.qs[1][3]);
  next()->q += (v4) {1, 2, 3, 4}; L("vec", s.q[2]);
  L("ptr", *next()->p += 11); L("ptrs", next()->ps[1][1] += 12); L("cell", cell[0] * 100 + cell[2]);
  L("step", *next()->p++); L("step", s.p - cell); L("char", next()->c[3] += 200); L("bump", next()->ps[1]++ - cell);
  L("t", t[row()].arr[1] += 4); L("t", t[0].arr[1]); L("w", (w++)->arr[2]--); L("w", w - t); L("w", t[0].arr[2]);
  return 0;
}
