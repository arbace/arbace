/* ci-run verdict: exit 0. A complex or a vector argument beside one with an effect, through `...`, a pointer and by name: read in its own turn,
   right to left, a structure at the call (c-order-rest-1224, doc/c/SPEC.md §13.3): cgo passed a call that goes by ci's machine the object's
   address, and the callee read what the effect left. The calls through ph and h one a
   function, plain in cgo: `...` is not. gcc 15.2's lines, -O0 and -O2 alike. */
#include <stdio.h>
#include <stdarg.h>
typedef int v4 __attribute__ ((vector_size (16))); struct s { int x, y; };
static _Complex double Z = 1 + 2i; static _Complex float Y = 3 + 4i; static v4 V = { 1, 2, 3, 4 }; static struct s S = { 5, 6 }; static double d = 1.5;
static int E (int n) { Z += 100; Y += 10; V += 7; S.x += 50; d += 1; return n; }
static void a (int n, ...) { va_list p; va_start (p, n); _Complex double z = va_arg (p, _Complex double); int i = va_arg (p, int); v4 v = va_arg (p, v4); int j = va_arg (p, int); struct s s = va_arg (p, struct s); va_end (p); printf ("a %d %g %d %d %d %d\n", n, __real z, i, v[1], j, s.x); }
static void b (_Complex double z, int i, v4 v, _Complex float y, struct s s) { printf ("b %g %d %d %g %d\n", __real z, i, v[1], __real y, s.x); }
static void c (int i, _Complex double z) { printf ("c %d %g\n", i, __real z); }
static void e (_Complex double z, int i) { printf ("e %d %g\n", i, __real z); }
static void f (int i, v4 z) { printf ("f %d %d\n", i, z[2]); }
static void g (v4 z, int i) { printf ("g %d %d\n", i, z[2]); }
static void h (int i, _Complex double z, int j, v4 v, int k, struct s s) { printf ("h %d %g %d %d %d %d\n", i, __real z, j, v[1], k, s.x); }
static void (*ph) (int, _Complex double, int, v4, int, struct s) = h;
static void z0 (void) { Z = 1 + 2i; V = (v4) { 1, 2, 3, 4 }; S.x = 5; }
static void t1 (void) { z0 (); ph (E (1), Z, 2, V, 3, S); }
static void t2 (void) { z0 (); ph (1, Z, 2, V, E (3), S); }
static void t3 (void) { z0 (); ph (1, Z, E (2), V, 3, S); }
static void t4 (void) { z0 (); h (E (1), Z, 2, V, 3, S); }
static void t5 (void) { z0 (); h (1, Z, E (2), V, 3, S); }
static void t6 (void) { z0 (); h (1, Z, 2, V, 3, S); }
int main (void)
{
  void (*pb) (_Complex double, int, v4, _Complex float, struct s) = b; void (*pc) (int, _Complex double) = c; void (*pe) (_Complex double, int) = e; void (*pf) (int, v4) = f; void (*pg) (v4, int) = g;
  void (*pa) (int, ...) = a; _Complex double lz = 7; v4 lv = { 1, 1, 1, 1 };
  a (1, Z, E (2), V, E (3), S); a (E (1), Z, 2, V, 3, S); a (1, Z, 2, V, E (3), S); pa (1, Z, E (2), V, E (3), S); a (1, lz, E (2), lv, (lz += 1, 4), S);
  b (Z, E (1), V, Y, S); pb (Z, E (1), V, Y, S); pb (Z, E (1), V, Y, S);
  pc (E (1), Z); pe (Z, E (1)); pf (E (1), V); pg (V, E (1)); c (E (1), Z); e (Z, E (1)); f (E (1), V); g (V, E (1));
  printf ("%d %g %d %g\n", E (1), d, E (2), d); a (0, Z * 2, E (1), V + 1, 5, S);
  t1 (); t2 (); t3 (); t4 (); t5 (); t6 ();
  return 0;
}
