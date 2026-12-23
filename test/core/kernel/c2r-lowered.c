/* A type whose alignment a typedef lowers (GNU's aligned(1); doc/core/SPEC.md §15.20): what a pointer to it points at may stand at any
   address, and is read and written there as a packed c2r_rt::Unaligned. It was the plain `*p`, which rustc's debug build
   aborts at (misaligned pointer dereference) and no -O may rely on. A scalar, an element, a structure whole and by member, a volatile
   one. The values are gcc 15's. C2R_FAULT una-plain. Arbace's own, EPL-1.0.
   c2r-text: (*(p as *mut c2r_rt::Unaligned<f64>)).0 = 1.5
   c2r-text: (*(p.wrapping_add(1usize) as *const c2r_rt::Unaligned<i32>)).0
   c2r-text: (*(&raw const (*p).a[1] as *const c2r_rt::Unaligned<i32>)).0
   c2r-text: (*(p as *mut c2r_rt::Unaligned<s>)).0 = v */
#include <stdio.h>
typedef int u1 __attribute__((aligned(1)));
typedef double d1 __attribute__((aligned(2)));
struct s { int x; short y; int a[2]; };
typedef struct s s1 __attribute__((aligned(1)));
typedef u1 *up;
static char b[64];
static int load(const u1 *p) { return *p + p[1]; }
static void step(u1 *p) { *p += 3; p[1]++; --*p; *p++ = 7; *p = *p * 2; }
static int arrow(s1 *p) { p->x = 4; p->a[1] = p->x + 1; p->y += 2; return p->x + p->a[1] + p->y; }
static struct s whole(const s1 *p) { struct s t = *p; return t; }
static void put(s1 *p, struct s v) { *p = v; }
static void vol(volatile u1 *p) { *p = 9; *p += 1; }
static double dbl(d1 *p) { *p = 1.5; *p *= 3; return *p; }
static int inner(s1 *p) { int *q = &p->a[0]; return (char *)q - (char *)p; }
int main(void) {
  up q = (up)(b + 1);
  *q = 5; q[1] = 6;
  printf("%d\n", load(q));
  step(q);
  printf("%d %d\n", q[0], q[1]);
  printf("%d\n", arrow((s1 *)(b + 3)));
  struct s w = whole((s1 *)(b + 3));
  printf("%d %d %d\n", w.x, w.y, w.a[1]);
  w.x = 11; put((s1 *)(b + 21), w);
  printf("%d %d\n", whole((s1 *)(b + 21)).x, ((s1 *)(b + 21))->a[1]);
  vol((u1 *)(b + 41)); printf("%d\n", *(u1 *)(b + 41));
  printf("%g %d\n", dbl((d1 *)(b + 50)), inner((s1 *)(b + 3)));
  return 0;
}
