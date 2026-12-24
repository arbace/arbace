/* ci-run verdict: exit 0. Floating constants whose places lie past every floating type's range (c-float-huge-1224, doc/c/SPEC.md
   §8.3): by a hexadecimal exponent past int's range or past the range's bits, and by a decimal exponent past int's range, each
   the infinity or the zero gcc 15.2 gives with its -Woverflow warning ("floating constant exceeds range", "truncated to zero"),
   in double, float, long double and _Float128; a zero mantissa zero whatever its exponent; one within the range kept exact (a mantissa of many zero digits bringing a huge exponent back into it).
   Before, repr/c's reading built the power exactly (0x1p1000000000L out of memory) or read the exponent into an int, a throw
   (0x1p4294967297, 0x0p99999999999L), and 1e3000000000 threw in BigDecimal's reading. Checks itself: abort on a difference. */
#include <stdio.h>
#include <stdlib.h>

static int n;
#define INF(x) do { if (!((x) > 0 && (x) == (x) * 2)) { printf("not inf: %s\n", #x); n++; } } while (0)
#define ZERO(x) do { if ((x) != 0) { printf("not zero: %s\n", #x); n++; } } while (0)

int main(void) {
  INF(0x1p4294967297L); INF(0x1p4294967297); INF(0x1p4294967297f); INF(0x1p4294967297F128);
  INF(0x1p1000000000L); INF(0x1p100000L); INF(1e3000000000L); INF(1e3000000000); INF(1e3000000000f);
  ZERO(0x1p-1000000000L); ZERO(0x1p-4294967297); ZERO(1e-3000000000L); ZERO(1e-3000000000F128); ZERO(0x0p99999999999L);
  long double w = 0x0.0000000000000000000000000000000000000000000000000000000000000000000000000000001p16600L;
  if (!(w == 0x1p16284L && w < 0x1p16285L)) { printf("not 2^16284\n"); n++; }
  long double v = 0.0000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000001e5200L;
  if (!(v == 1e4899L && v < 1e4900L)) { printf("not 1e4899\n"); n++; }
  printf("%Le %e %Le\n", 0x1p4294967297L, -1e3000000000, -0x1p-1000000000L);
  if (n) abort();
  return 0;
}
