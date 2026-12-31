/* An expression whose values are all bare numbers (doc/core/SPEC.md §15.25): a conditional of constants under an operator, `(c ? 3 : 1)
   << 6 >> n` (test/core/kernel/rungs/c/r6_matrix.c), has no type in Rust until something gives it one, and a method's receiver or
   a `let` of no type does not: rustc's E0689, or i32 where C's type is another (a long's bits lost, a float computed as a double).
   Every place c2r prints a receiver, a cast, a comparison, a switch's value or a binding of one. Controls lit-ops (conditionals
   alone, the rule before) and lit-bare. Arbace's own.
   c2r-run: equal */
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
volatile int v1 = 1, v0 = 0; int n6 = 6;
typedef unsigned long ul; typedef unsigned u; typedef unsigned char uc;
static long side(long x) { return x + 1; }
static void ld(long double x) { ul m; unsigned short e; __builtin_memcpy(&m, &x, 8); __builtin_memcpy(&e, (char *)&x + 8, 2); printf("ld %lx %x\n", m, e); }
int main(void)
{
  int c = v1, d = v0;
  printf("shr %d\n", ((c ? 3 : 1) << n6) >> (d + 1));
  printf("shl %ld\n", ((c ? 3L : 1L) | 8) << (n6 + 40));
  printf("shr2 %ld\n", ((c ? 3L : 1L) << 40) >> n6);
  printf("cst %u\n", (u)(((c ? 3ul : 1ul) << 40) >> 38));
  printf("cmp %d\n", ((c ? 3ul : 1ul) << 40) > ((d ? 3ul : 1ul) << 38));
  printf("cmp0 %d\n", ((c ? 3ul : 1ul) << 40) == 0);
  printf("not %d\n", !((c ? 3ul : 1ul) << 40));
  printf("neg %d\n", -((c ? 3 : 1) ^ 5));
  printf("abs %d %ld\n", abs(c ? -3 : 1), labs(c ? -3L : 1L));
  printf("add %d\n", ((c ? 3 : 1) & (d ? 7 : 6)) + 1);
  printf("sub %u\n", (~(c ? 3u : 1u)) - 1u);
  printf("pop %d\n", __builtin_popcount((c ? 3 : 1) << 2));
  printf("popl %d\n", __builtin_popcountl((c ? 3l : 1l) << 42));
  printf("clz %d %d\n", __builtin_clz((c ? 3u : 1u) << 2), __builtin_ctz(((c ? 6 : 1) | 8) << 1));
  printf("bsw %x\n", __builtin_bswap32((c ? 3u : 1u) << 2));
  printf("isd %d\n", __builtin_isdigit((c ? 48 : 1) | 1));
  printf("flt %.9g\n", (double)((c ? 1.1f : 2.2f) * (d ? 3.3f : 4.4f)));
  printf("flt2 %d\n", (double)((c ? 1.1f : 2.2f) * (d ? 3.3f : 4.4f)) == 1.1 * 4.4);
  printf("nan %d %d\n", !!__builtin_isnan(c ? 1.5 : 2.5), !!__builtin_signbitf(c ? -1.5f : 2.5f));
  printf("nan2 %d\n", !!__builtin_signbit((c ? -1.5 : 2.5) * (d ? 3.0 : 4.0)));
  printf("uch %d\n", (uc)(c ? 300 : 1));
  printf("uch2 %d\n", (uc)((c ? 300 : 1) << 1));
  printf("big %ld\n", (long)((c ? 4000000000u : 3u) >> 1));
  long acc = 1; acc += (c ? 3 : 1) << n6; printf("upd %ld\n", acc);
  int e2 = (c ? 3 : 1) ?: 5; printf("elv %d %d\n", e2, -((c ? 3 : 0) ?: 5));
  printf("cma %d\n", (side(1), (c ? 3 : 1) << 2) >> n6);
  printf("sxp %d\n", -({ side(2); (c ? 3 : 1) << 2; }));
  printf("mul %d\n", ((c ? 3 : 1) % (d ? 2 : 5)) * 2);
  printf("ovf %d\n", ({ int r; __builtin_add_overflow((c ? 3 : 1) << 1, 2, &r); r; }));
  printf("cmps %d\n", ((c ? 3 : 1) > (d ? 2 : 5)) + 1);
  printf("dvl %ld\n", ((c ? 3l : 1l) << 33) / (d ? 1l : 5l));
  printf("flong %.17g\n", (double)((c ? 3ul : 1ul) << 62));
  ld(c ? 18446744073709551615ul : 9223372036854775809ul); ld(1 ? 18446744073709551615ul : 3ul);
  ld(d ? 1l : -9007199254740993l); ld(c ? 4294967295u : 1u);
  int *p = &n6; printf("ptr %d\n", *(p + (((c ? 3 : 1) << 1) - 6)));
  switch ((c ? 3ul : 1ul) << 40) { case 3ul << 40: puts("sw"); break; default: puts("swd"); }
  printf("cond %d\n", ((c ? 3ul : 1ul) << 40) ? 4 : 5);
  if ((c ? 3ul : 1ul) << 40 && d == 0) puts("and");
  return 0;
}
