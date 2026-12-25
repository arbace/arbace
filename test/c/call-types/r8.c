/* param-width-1224: functions called through a pointer of another type (6.5.2.2p9, undefined; the ABI answers): a parameter in a slot, one
   beside an aggregate's address, one in the frame, a K&R one, a variadic function's, one never read, a nested function's. */
#include <stdio.h>
#include <stdarg.h>
struct big { long a[4]; };
static int st (int x) { return x < 0 ? -1 : x > 0; }
static struct big sr (long p, int x, unsigned y) { struct big b = { { p, x, y, 0 } }; return b; }
static int own (int x) { int *p = &x; return *p < 0; }
static long kr (x) int x; { return x; }
static long var (int n, ...) { va_list a; va_start (a, n); long r = n + va_arg (a, long); va_end (a); return r; }
static void none (int x) { }
static long rec (unsigned x) { return x; }
static int notaken (int x) { return x; }
int main (void) {
  int out = 5;
  long nest (int x) { return x + out; }
  int (*a) (unsigned) = (void *) st;
  struct big (*b) (long, unsigned, int) = (void *) sr;
  int (*c) (unsigned) = (void *) own;
  long (*d) (unsigned) = (void *) kr, (*e) (unsigned, ...) = (void *) var, (*f) (int) = (void *) rec, (*g) (unsigned) = (void *) nest;
  void (*h) (long) = (void *) none; h (1L << 40);
  struct big z = b (7, 4294967295u, -1);
  printf ("%d %ld %ld %ld %d %ld %ld %ld %ld %d\n", a (4294967295u), z.a[0], z.a[1], z.a[2], c (4294967295u), d (4294967295u), e (4294967295u, 1L), f (-1), g (4294967290u), notaken (3));
  return 0;
}
