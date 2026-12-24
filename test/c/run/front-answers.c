/* what the front end answers, of which a road made another thing (cgo-alias-1224): an argument for a transparent union (cgo's Go did not build), the kinds of
   inline (c2r's Rust named a function twice), __builtin_constant_p of a constant expression (cgo: 0). gcc 15.2's lines, -O0 and -O2 alike.
   Control constant-p (cgo_faults): the 0 again. */
#include <stdio.h>
typedef union { int *i; float *f; const void *v; } up __attribute__ ((transparent_union));
typedef union { int i; unsigned u; } ui __attribute__ ((transparent_union));
static int g (up x) { return *x.i; }
static float gf (up x) { return *x.f; }
static int h (ui x, int k) { x.i += k; return x.i; }
static int two (up a, up b) { return *a.i - *b.i; }
inline int a (void) { return 1; } extern inline int a (void);
static inline int b (void) { return 2; }
extern inline __attribute__ ((gnu_inline)) int c (void) { return 3; }
int c (void) { return 4; }
inline __attribute__ ((always_inline)) static int d (void) { return 5; }
enum { E = 3 }; int vx = 5;
int main (void)
{
  int x = 5, y = 7; float z = 2.5f; int (*p) (up) = g; up w = { .f = &z };
  printf ("%d %g %d %d\n", g (&x), gf (&z), h (4, 3), two (&y, &x)); printf ("%d %g %d\n", p (&y), gf (w), g ((void *) &x));
  printf ("%d %d %d %d\n", a (), b (), c (), d ());
  printf ("%d %d %d %d %d %d\n", __builtin_constant_p (1 + 1), __builtin_constant_p (vx), __builtin_constant_p (E), __builtin_constant_p (2.0 * 3), __builtin_constant_p (vx + 1),
          __builtin_constant_p (sizeof x));
  return 0;
}
