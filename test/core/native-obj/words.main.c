/* Our own writing. */
#include <stdio.h>
typedef unsigned long ul; typedef __int128 w; typedef unsigned __int128 uw;
w sum(w, long, w); uw late(int, int, int, int, int, uw, int, int, uw); int bought(uw *, uw *, ul, ul); w both(w); uw far(uw); w through(w (*)(w, long, w), w); w narrow(int);
w their_sum(w a, long k, w b) { return a * k - b; }
uw their_late(int p, int q, int r, int s, int t, uw b, int c, int d, uw e) { return (b << (p + q + r + s + t)) ^ ((uw)(ul)c << 70) ^ (uw)(ul)d << 33 ^ e; }
static void show(uw v) { printf("%lx %lx\n", (ul)(v >> 64), (ul)v); }
int main(void) {
  uw a = (uw)0x1234567890abcdefull << 64 | 0xfedcba0987654321ull, at = a, old = a;
  show(sum(a, -7, 11)); show(late(1, 2, 3, 4, 5, a, 6, 7, ~a)); show(both(a)); show(far(a)); show(through(sum, a)); show(narrow(-3));
  printf("%d\n", bought(&at, &old, ~5ul, 6)); show(at); printf("%d\n", bought(&at, &old, 7, 1ul << 61)); show(at); show(old);
  return 0;
}
