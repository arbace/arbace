/* Our own writing. */
#include <stdio.h>
typedef unsigned long ul; typedef __int128 w; typedef unsigned __int128 uw;
uw uq(uw, uw), ur(uw, uw), kept(uw, uw, uw *); w sq(w, w), sr(w, w); ul high(ul, ul), scaled(ul, ul, ul); long both(long, long, long); int by_zero(uw, int);
/* what clang's object calls: a quotient's bits from the top one on */
static uw by(uw a, uw b, uw *r) { uw q = 0, m = 0; for (int i = 127; i >= 0; i--) { int out = m >> 127; m = m << 1 | (a >> i & 1); if (out || m >= b) m -= b, q |= (uw)1 << i; } *r = m; return q; }
uw __udivti3(uw a, uw b) { uw r; return by(a, b, &r); } uw __umodti3(uw a, uw b) { uw r; by(a, b, &r); return r; } static uw size(w a) { return a < 0 ? -(uw)a : (uw)a; }
w __divti3(w a, w b) { uw r, q = by(size(a), size(b), &r); return (a < 0) != (b < 0) ? -q : q; } w __modti3(w a, w b) { uw r; by(size(a), size(b), &r); return a < 0 ? -r : r; }
static void show(uw v) { printf(" %lx:%lx", (ul)(v >> 64), (ul)v); }
int main(void) {
  static const ul p[] = { 0, 1, 10, 0xffffffff, 0x100000000, 0x100000001, 0x123456789abcdef, 0x7fffffffffffffff, 0x8000000000000000, 0x8000000000000001, ~0ul };
  int n = sizeof p / sizeof *p; ul sum = 0;
  for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) for (int k = 0; k < n; k++) for (int l = 0; l < n; l++) {
    uw a = (uw)p[i] << 64 | p[j], b = (uw)p[k] << 64 | p[l], r; if (!b) continue;
    uw q = uq(a, b), m = ur(a, b), t = kept(a, b, &r); if (q * b + m != a || m >= b || q != t || r != m) { printf("wrong:"); show(a); show(b); show(q); show(m); printf("\n"); return 1; }
    uw x = (uw)sq(a, b), y = (uw)sr(a, b);
    for (int z = 0; z < 2; z++) sum = sum * 31 + (ul)(q >> 64 * z) * 3 + (ul)(m >> 64 * z) * 5 + (ul)(x >> 64 * z) * 7 + (ul)(y >> 64 * z);
    if ((i * 7 + j * 5 + k * 3 + l) % 997 == 0) { show(a); show(b); printf(" ="); show(q); show(m); show(x); show(y); printf("\n"); } }
  printf("%lx\n%lx %lx %ld %d\n", sum, high(-1, 1ul << 32), scaled(-1, -1, -1), both(1l << 62, -9, 1l << 40), by_zero(77, 0));
  return 0;
}
