/* ci-run verdict: exit 0. A long double operation with a NaN operand gives that NaN (x87's rule, gcc's -O0 code: fadd,
   fsub, fmul and fdiv of a quiet NaN return it; of two quiet NaNs the one with the larger significand), its sign and payload
   kept (queue 840's fix round, after-tag 149). ci's crt (go/arbace/crt/wide.ae's qAddSub, qMul and qDiv) returned x87's
   default NaN instead, its sign set and its payload dropped: `nan + 1.0L` was -nan, printed "-nan" where gcc prints "nan";
   recorded :fail, class wide-nan-sign, until queue 854 fixed it (crt's qprop; wide-nan-rules.c has more). Each result is checked by its
   bits (the low 64 bits, then the sign and the 15-bit exponent) against x87's rule; the operands are volatile, so no
   folding takes part. gcc 15.2's run is owed to the oracle tier (bin/ci record-ref --corpus ci-run --only wide-nan-prop.c).
   The program checks itself (abort on a difference), its output flushed before abort keeps every FAIL line. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int fails;
static unsigned long long lo(long double x) { unsigned long long w[2] = {0, 0}; memcpy(w, &x, 10); return w[0]; }
static unsigned hi(long double x) { unsigned long long w[2] = {0, 0}; memcpy(w, &x, 10); return (unsigned)(w[1] & 0xffff); }
static long double ld(unsigned long long l, unsigned h) {
  unsigned long long w[2] = {l, h};
  long double x = 0;
  memcpy(&x, w, 10);
  return x;
}
static void bits(const char *what, long double x, unsigned long long wl, unsigned wh) {
  printf("%-14s %016llx %04x\n", what, lo(x), hi(x));
  if (lo(x) != wl || hi(x) != wh) { printf("FAIL %s: want %016llx %04x\n", what, wl, wh); fails++; }
}

int
main (void)
{
  /* quiet NaNs with payloads: p positive, q positive with a larger significand, n negative */
  volatile long double p = ld(0xc000000000001234ULL, 0x7fff), q = ld(0xc000000000005678ULL, 0x7fff);
  volatile long double n = ld(0xc000000000001234ULL, 0xffff), one = 1.0L, two = 2.0L;
  bits("p", p, 0xc000000000001234ULL, 0x7fff);
  bits("p + 1", p + one, 0xc000000000001234ULL, 0x7fff);
  bits("1 - p", one - p, 0xc000000000001234ULL, 0x7fff);
  bits("p * 2", p * two, 0xc000000000001234ULL, 0x7fff);
  bits("2 / p", two / p, 0xc000000000001234ULL, 0x7fff);
  bits("p + q", p + q, 0xc000000000005678ULL, 0x7fff);
  bits("n + 1", n + one, 0xc000000000001234ULL, 0xffff);
  {
    char buf[32];
    long double r = p + one;
    snprintf(buf, sizeof buf, "%Lf", r);
    printf("%-14s %s\n", "%Lf p + 1", buf);
    if (strcmp(buf, "nan")) { printf("FAIL %%Lf p + 1: want nan\n"); fails++; }
  }

  printf("wide-nan-prop: %d failing\n", fails);
  fflush(stdout);
  if (fails) abort();
  return 0;
}
