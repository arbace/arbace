/* ci-run verdict: exit 0. A _Float128 NaN converted to long double keeps its sign and the top of its payload (queue 840's
   fix round, after-tag 150): gcc's __trunctfxf2 (libgcc's soft-fp, FP_TRUNC) keeps the sign, takes the fraction's top 63
   bits and sets the quiet bit, and x87's significand carries its integer bit. ci's crt (go/arbace/crt/wide.ae's Conv)
   returned x87's default NaN instead, its sign set and its payload dropped, so <math.h>'s signbit of a positive _Float128
   NaN (musl's macro: through long double) read 1; recorded :fail, class wide-nan-sign, until queue 854 fixed it (crt's
   qnanconv; wide-nan-conv.c has more). The payload sits in the fraction's top 48 bits, so the truncation drops no bit set: binary128's
   high word 0x7fff812345678000 (low word 0) is x87's significand 0xc091a2b3c0000000 (0x8000000000000000, the integer
   bit, or 0x812345678000 << 15), its sign and exponent 0x7fff; the negative one's 0xffff. gcc 15.2's run is owed to the
   oracle tier (bin/ci record-ref --corpus ci-run --only f128-nan-to-ld.c). The program checks itself (abort on a
   difference), its output flushed before abort keeps every FAIL line. */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int fails;
static unsigned long long lo(long double x) { unsigned long long w[2] = {0, 0}; memcpy(w, &x, 10); return w[0]; }
static unsigned hi(long double x) { unsigned long long w[2] = {0, 0}; memcpy(w, &x, 10); return (unsigned)(w[1] & 0xffff); }
static _Float128 q128(unsigned long long h, unsigned long long l) {
  unsigned long long w[2] = {l, h};
  _Float128 x;
  memcpy(&x, w, 16);
  return x;
}
static void bits(const char *what, long double x, unsigned long long wl, unsigned wh) {
  printf("%-18s %016llx %04x\n", what, lo(x), hi(x));
  if (lo(x) != wl || hi(x) != wh) { printf("FAIL %s: want %016llx %04x\n", what, wl, wh); fails++; }
}
static void flag(const char *what, int got, int want) {
  printf("%-18s %d\n", what, got);
  if (got != want) { printf("FAIL %s: want %d\n", what, want); fails++; }
}

int
main (void)
{
  volatile _Float128 p = q128(0x7fff812345678000ULL, 0), n = q128(0xffff812345678000ULL, 0);
  long double lp = p, ln = n;
  bits("(long double) p", lp, 0xc091a2b3c0000000ULL, 0x7fff);
  bits("(long double) n", ln, 0xc091a2b3c0000000ULL, 0xffff);
  flag("signbit lp", !!signbit (lp), 0);
  flag("signbit ln", !!signbit (ln), 1);
  /* <math.h>'s signbit of the _Float128 itself: musl's macro takes it as a long double */
  flag("signbit p", !!signbit (p), 0);
  flag("signbit n", !!signbit (n), 1);

  printf("f128-nan-to-ld: %d failing\n", fails);
  fflush(stdout);
  if (fails) abort();
  return 0;
}
