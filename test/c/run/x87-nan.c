/* ci-run verdict: exit 0. The bits of the NaN that long double arithmetic makes, as x86-64's x87 makes them (queue 778,
   review 775's M4: crt gave the indefinite, the negative default NaN, for every NaN result). The rule is Intel's SDM vol. 1,
   §4.8.3.5 and Table 4-7, the x87 FPU column: one source a NaN, the result is that NaN quieted (the quiet bit set, sign and
   payload kept; a signaling one raises FE_INVALID); both NaNs, the one with the larger significand, quieted (so of a
   signaling and a quiet one the quiet one); neither (an invalid operation: inf-inf, 0*inf, 0/0, inf/inf), the indefinite,
   sign set, c000000000000000; a pseudo-NaN operand (the integer bit clear, unsupported since the 387), an invalid
   operation too. The table is silent on two NaNs of equal significands and opposite signs: crt takes libgcc's soft-fp
   choice (i386 sfp-machine.h, _FP_CHOOSENAN), whose rows wait for x86-64 hardware in pending/x87-nan-tie.c, so none is
   here (review 780's M1). A conversion to and from _Float128 keeps a NaN's sign and payload's top, quieted, FE_INVALID for
   a signaling one (libgcc's soft-fp extend and trunc). Checks itself: each result's significand, sign and exponent and
   FE_INVALID against those bits, worked out by hand from the SDM; a row that differs is printed and the status is their
   count. The level is gcc's -O0 (the corpus's): gcc 15.2's run on x86-64 confirms it there, 0 rows differ, exit 0 (main
   2026-12-22T07:49Z, the queue's data/ciself/answers-amd64.txt, after-tag 451); at -O2 36 rows differ, the ones whose
   operands gcc commutes or folds, so this verdict holds at -O0 only. Its output:
     NAN + 1.0L: nan
     0 rows differ */
#include <stdio.h>
#include <fenv.h>
#include <math.h>
union L { long double l; struct { unsigned long long m; unsigned short se; } b; };
static long double mk(unsigned long long m, unsigned se) { union L u; u.l = 0; u.b.m = m; u.b.se = (unsigned short)se; return u.l; }
static int bad;
static void row(const char *name, int op, long double r, unsigned long long em, unsigned ese, int eflag) {
  union L u; u.l = r; int f = fetestexcept(FE_INVALID) ? 1 : 0;
  int ok = u.b.m == em && u.b.se == ese && f == eflag;
  if (!ok) bad++;
  if (!ok) printf("%c %-13s %016llx %04x %d, want %016llx %04x %d\n", op, name, u.b.m, u.b.se, f, em, ese, eflag);
}
static void u64(const char *name, unsigned long long got, unsigned long long exp, int eflag) {
  int f = fetestexcept(FE_INVALID) ? 1 : 0, ok = got == exp && f == eflag;
  if (!ok) { bad++; printf("c %-13s %016llx %d, want %016llx %d\n", name, got, f, exp, eflag); }
}
static long double ap(int op, long double x, long double y) {
  feclearexcept(FE_ALL_EXCEPT);
  switch (op) { case '+': return x + y; case '-': return x - y; case '*': return x * y; default: return x / y; }
}
int main(void) {
  long double qa = mk(0xc000000000001234ull, 0x7fff), qb = mk(0xc000000000005678ull, 0xffff);
  long double sa = mk(0x8000000000001234ull, 0x7fff), sb = mk(0x8000000000005678ull, 0x7fff);
  /* pseudo-NaNs: the exponent's ones, the integer bit clear (quiet bit set, and clear) */
  long double pq = mk(0x4000000000001234ull, 0x7fff), ps = mk(0x0000000000001234ull, 0xffff);
  long double one = 1.0L, two = 2.0L, inf = mk(0x8000000000000000ull, 0x7fff), z = 0.0L;
  const char *ops = "+-*/";
  for (int k = 0; k < 4; k++) {
    int op = ops[k];
    row("qa,1", op, ap(op, qa, one), 0xc000000000001234ull, 0x7fff, 0);
    row("2,qa", op, ap(op, two, qa), 0xc000000000001234ull, 0x7fff, 0);
    row("qa,qb", op, ap(op, qa, qb), 0xc000000000005678ull, 0xffff, 0);
    row("qb,qa", op, ap(op, qb, qa), 0xc000000000005678ull, 0xffff, 0);
    row("sa,1", op, ap(op, sa, one), 0xc000000000001234ull, 0x7fff, 1);
    row("2,sa", op, ap(op, two, sa), 0xc000000000001234ull, 0x7fff, 1);
    row("sa,qb", op, ap(op, sa, qb), 0xc000000000005678ull, 0xffff, 1);
    row("qb,sa", op, ap(op, qb, sa), 0xc000000000005678ull, 0xffff, 1);
    row("qa,sb", op, ap(op, qa, sb), 0xc000000000001234ull, 0x7fff, 1);
    row("sa,sb", op, ap(op, sa, sb), 0xc000000000005678ull, 0x7fff, 1);
    row("sb,sa", op, ap(op, sb, sa), 0xc000000000005678ull, 0x7fff, 1);
    /* the invalid operations: the indefinite (sign set, quiet, payload 0), a pseudo-NaN operand's too */
    row("pq,1", op, ap(op, pq, one), 0xc000000000000000ull, 0xffff, 1);
    row("qa,pq", op, ap(op, qa, pq), 0xc000000000000000ull, 0xffff, 1);
    row("ps,qb", op, ap(op, ps, qb), 0xc000000000000000ull, 0xffff, 1);
    switch (op) {
    case '+': row("inf,-inf", op, ap(op, inf, -inf), 0xc000000000000000ull, 0xffff, 1); break;
    case '-': row("inf,inf", op, ap(op, inf, inf), 0xc000000000000000ull, 0xffff, 1); break;
    case '*': row("0,inf", op, ap(op, z, inf), 0xc000000000000000ull, 0xffff, 1); break;
    default: row("0,0", op, ap(op, z, z), 0xc000000000000000ull, 0xffff, 1);
             row("inf,inf", op, ap(op, inf, inf), 0xc000000000000000ull, 0xffff, 1);
    }
  }
  /* review 775's three ldx.c rows, and NAN + 1.0L printed */
  row("1,qNaN+1234", '+', ap('+', one, qa), 0xc000000000001234ull, 0x7fff, 0);
  row("q+1234,q-5678", '+', ap('+', qa, qb), 0xc000000000005678ull, 0xffff, 0);
  row("s+1234,1", '+', ap('+', sa, one), 0xc000000000001234ull, 0x7fff, 1);
  /* x87's format to _Float128 and back: the sign and the payload's top kept, quieted; FE_INVALID for a signaling one */
  {
    union { _Float128 q; unsigned long long h[2]; } v;
    feclearexcept(FE_ALL_EXCEPT); v.q = (_Float128)qb;
    u64("(f128)qb hi", v.h[1], 0xffff800000000000ull | (0x5678ull >> 15), 0);
    u64("(f128)qb lo", v.h[0], 0x5678ull << 49, 0);
    feclearexcept(FE_ALL_EXCEPT);
    row("(ld)(f128)qb", 'c', (long double)v.q, 0xc000000000005678ull, 0xffff, 0);
    feclearexcept(FE_ALL_EXCEPT); v.q = (_Float128)sa;
    u64("(f128)sa hi", v.h[1], 0x7fff800000000000ull | (0x1234ull >> 15), 1);
    feclearexcept(FE_ALL_EXCEPT);
    row("(ld)(f128)sa", 'c', (long double)v.q, 0xc000000000001234ull, 0x7fff, 0);
  }
  feclearexcept(FE_ALL_EXCEPT);
  printf("NAN + 1.0L: %Lf\n", (long double)NAN + 1.0L);
  printf("%d rows differ\n", bad);
  return bad;
}
