/* ci-run verdict: exit 0. crops-silent-1223 (main's silent-limits report, ten 4; test/rust/divergences.edn's :ci-param-width): a
   parameter narrower than its caller's argument, a function called through a pointer of another type as Rust's lowering calls C's
   rust_int8_to_int32 (an unsigned char for its i8). The callee narrows it on entry (gcc's -O0 stores the byte and loads it again;
   the x86-64 and AArch64 ABIs leave the bits above it to the callee): -1, 255, -1, 65535, as gcc 15.2 gives, where ci read the
   caller's whole value (255, 255, 65535, 65535). A narrowed parameter added to a long gives 0. Checks itself; prints the five. */
#include <stdio.h>
typedef int (*widened) (long);
static int s8 (signed char x) { return x; }
static int u8 (unsigned char x) { return x; }
static int s16 (short x) { return x; }
static int u16 (unsigned short x) { return x; }
static long through (signed char x, long y) { return x + y; }
int main (void)
{
  volatile widened f8 = (widened) s8, g8 = (widened) u8, f16 = (widened) s16, g16 = (widened) u16;
  long (*volatile t) (long, long) = (long (*) (long, long)) through;
  int a = f8 (255), b = g8 (-1), c = f16 (0xffff), d = g16 (-1);
  long e = t (0x1ff, 1);
  printf ("%d %d %d %d %ld\n", a, b, c, d, e);
  return !(a == -1 && b == 255 && c == -1 && d == 65535 && e == 0);
}
