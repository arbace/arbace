/* CR12's long double conversions and comparisons natively (cr12-next-1221, doc/core/BACKEND-PILOT.md §23, CR12-P43): x87's
   and _Float128's compares with an infinity or a NaN (crt's CmpOp: an infinity ordered by its key, a NaN unordered, every op
   false but !=, FE_INVALID for an ordered op and for a signaling NaN), x87 to double and float (crt's Float64 and fbits:
   rounded to nearest even with FE_INEXACT, a carry into the next binade, zeros, infinities, a NaN quiet with its payload's
   top bits and FE_INVALID when signaling; what stays the step: a denormal or an unnormal, a result out of the normal range, a
   rounding mode other than nearest when bits drop) and double and float to x87 (crt's WFromFloat64 and qOfBits: zeros,
   subnormals, infinities and NaNs), the conversions under each rounding mode, the flags read after each. A C program built
   without musl (CI_NO_MUSL=1 bin/ci nodes) into native-ldconv.nodes, raised into native-ldconv.core
   (arbace.kernel.cstruct/flat-text, unit name native-ldconv); fetestexcept, feclearexcept and __fesetround are ci's natives
   (crt's FFlags and RoundMode), its output through write(2). bin/core-kernel native-sample runs it natively against the
   evaluator and native-ldconv.out, its compares' and conversions' steps bounded. Item 454 (cr12-x87u-1222, §23.9) moved
   native-ldconv.out (and the status, 50 to 22: the hashes are chained, so all four lines move): its pseudo-infinity, pseudo-NaNs,
   unnormal and pseudo-zero are invalid operands now, as gcc 15.2's x86-64 code takes them (the queue's data/rv12: a compare
   unordered with FE_INVALID, a conversion the indefinite with FE_INVALID), where crt had taken them as values. */
long __syscall3(long, long, long, long);
int feclearexcept(int);
int fetestexcept(int);
int __fesetround(int);
static void say(const char *tag, unsigned long v) {
  char b[48]; int k = 0;
  while (*tag) b[k++] = *tag++;
  b[k++] = ' ';
  for (int i = 60; i >= 0; i -= 4) b[k++] = "0123456789abcdef"[(v >> i) & 15];
  b[k++] = '\n';
  __syscall3(1, 1, (long)b, k);
}
static unsigned long h = 1469598103934665603ul;
static void mix(unsigned long v) { h = (h ^ v) * 1099511628211ul; }
union L { long double l; unsigned long m[2]; };
union Q { _Float128 q; unsigned long m[2]; };
union D { double d; unsigned long u; };
union F { float f; unsigned u; };
static unsigned long dbits(double d) { union D u; u.d = d; return u.u; }
static unsigned long fbits(float f) { union F u; u.f = f; return u.u; }
static long double lv[64];
static _Float128 qv[16];
static double dv[24];
static float fv[8];
static int nl, nq, nd, nf;
static void addl(unsigned long m, unsigned long se) { union L u; u.m[0] = m; u.m[1] = se; lv[nl++] = u.l; }
static void addq(unsigned long lo, unsigned long hi) { union Q u; u.m[0] = lo; u.m[1] = hi; qv[nq++] = u.q; }
static void addd(unsigned long b) { union D u; u.u = b; dv[nd++] = u.d; }
static void addf(unsigned b) { union F u; u.u = b; fv[nf++] = u.f; }
/* every compare of x87's values, each op's result and FE_INVALID */
static unsigned long cmpl(int n) {
  for (int i = 0; i < n; i++)
    for (int j = 0; j < n; j++) {
      long double a = lv[i], b = lv[j];
      unsigned r = 0, f = 0;
      feclearexcept(63); r |= a == b; f |= fetestexcept(1);
      feclearexcept(63); r |= (a != b) << 1; f |= fetestexcept(1) << 1;
      feclearexcept(63); r |= (a < b) << 2; f |= fetestexcept(1) << 2;
      feclearexcept(63); r |= (a <= b) << 3; f |= fetestexcept(1) << 3;
      feclearexcept(63); r |= (a > b) << 4; f |= fetestexcept(1) << 4;
      feclearexcept(63); r |= (a >= b) << 5; f |= fetestexcept(1) << 5;
      mix(r | f << 8 | (unsigned long)(i * 64 + j) << 16);
    }
  return h;
}
static unsigned long cmpq(void) {
  for (int i = 0; i < nq; i++)
    for (int j = 0; j < nq; j++) {
      _Float128 a = qv[i], b = qv[j];
      unsigned r = 0, f = 0;
      feclearexcept(63); r |= a == b; f |= fetestexcept(1);
      feclearexcept(63); r |= (a != b) << 1; f |= fetestexcept(1) << 1;
      feclearexcept(63); r |= (a < b) << 2; f |= fetestexcept(1) << 2;
      feclearexcept(63); r |= (a <= b) << 3; f |= fetestexcept(1) << 3;
      feclearexcept(63); r |= (a > b) << 4; f |= fetestexcept(1) << 4;
      feclearexcept(63); r |= (a >= b) << 5; f |= fetestexcept(1) << 5;
      mix(r | f << 8 | (unsigned long)(i * 64 + j) << 16);
    }
  return h;
}
/* x87 to double and float under each rounding mode: the bits and the flags */
static unsigned long narrow(int from, int to) {
  for (int m = 0; m < 4; m++) {
    __fesetround(m << 10);
    for (int i = from; i < to; i++) {
      long double x = lv[i];
      feclearexcept(63); double d = x; int fd = fetestexcept(63);
      feclearexcept(63); float f = (float)x; int ff = fetestexcept(63);
      mix(dbits(d)); mix(fbits(f)); mix((unsigned long)(fd | ff << 8 | m << 16 | i << 20));
    }
  }
  __fesetround(0);
  return h;
}
/* double and float to x87: the limbs and the flags */
static unsigned long widen(void) {
  for (int i = 0; i < nd; i++) {
    double d = dv[i];
    feclearexcept(63); union L u; u.m[1] = 0; u.l = d; int f = fetestexcept(63);
    mix(u.m[0]); mix((u.m[1] & 0xffff) | (unsigned long)f << 16 | (unsigned long)i << 24);
  }
  for (int i = 0; i < nf; i++) {
    float g = fv[i];
    feclearexcept(63); union L u; u.m[1] = 0; u.l = g; int f = fetestexcept(63);
    mix(u.m[0]); mix((u.m[1] & 0xffff) | (unsigned long)f << 16 | (unsigned long)i << 24);
  }
  return h;
}
int main(void) {
  /* compares: zeros, normals, a denormal and a pseudo-denormal (scaled as exponent 1), the largest finite, infinities and a
     pseudo-infinity (the integer bit 0: unsupported since the 387, an invalid operand, item 454), quiet and signaling NaNs,
     pseudo-NaNs (invalid operands too) */
  addl(0, 0); addl(0, 0x8000); addl(0x8000000000000000ul, 0x3fff); addl(0x8000000000000000ul, 0xbfff);
  addl(0xc000000000000000ul, 0x4000); addl(1, 0); addl(0x8000000000000000ul, 0); addl(0x8000000000000000ul, 1);
  addl(~0ul, 0x7ffe); addl(~0ul, 0xfffe); addl(0x8000000000000000ul, 0x7fff); addl(0x8000000000000000ul, 0xffff);
  addl(0, 0x7fff); addl(0, 0xffff); addl(0xc000000000000000ul, 0x7fff); addl(0xc000000000001234ul, 0xffff);
  addl(0x8000000000000001ul, 0x7fff); addl(1, 0xffff); addl(0x4000000000000000ul, 0x7fff);
  int ncmp = nl;
  /* to double and float: exact, below a half, ties to even and to odd, above a half, a carry into the next binade (each
     for the double's 11 dropped bits and the float's 40), the edges of each format's normal range (the largest binade,
     a carry past it, the smallest normal, below it), a negative value, 0.1, zeros and a pseudo-zero, a denormal (its step) and an
     unnormal, infinities and a pseudo-infinity, NaNs quiet and signaling with payloads, a pseudo-NaN (the pseudo-zero, the
     unnormal, the pseudo-infinity and the pseudo-NaN the indefinite with FE_INVALID, item 454) */
  int from = nl;
  addl(0x8000000000000000ul, 0x3fff); addl(0x80000000000003fful, 0x3fff); addl(0x8000000000000400ul, 0x3fff);
  addl(0x8000000000000c00ul, 0x3fff); addl(0x8000000000000401ul, 0x3fff); addl(~0ul, 0x3fff);
  addl(0x8000018000000000ul, 0x3fff); addl(0x8000008000000000ul, 0x3fff); addl(0x8000007ffffffffful, 0x3fff);
  addl(~0ul, 0x43fe); addl(0x8000000000000000ul, 0x43fe); addl(0xfffffffffffff800ul, 0x43fe);
  addl(0x8000000000000001ul, 0x3c01); addl(0x8000000000000000ul, 0x3c00); addl(~0ul, 0x407e);
  addl(0xffffff0000000000ul, 0x407e); addl(0x8000000000000001ul, 0x3f81); addl(0x8000000000000c00ul, 0xbfff);
  addl(0xcccccccccccccccdul, 0x3ffb); addl(0, 0); addl(0, 0x8000); addl(0, 0x1234); addl(1, 0); addl(0x4000000000000000ul, 0x3fff);
  addl(0x8000000000000000ul, 0x7fff); addl(0x8000000000000000ul, 0xffff); addl(0, 0x7fff);
  addl(0xc000123456789abcul, 0x7fff); addl(0xc000123456789abcul, 0xffff); addl(0x8000abcdef012345ul, 0x7fff);
  addl(1, 0xffff); addl(0x4000000000000123ul, 0x7fff);
  int to = nl;
  /* _Float128: zeros, normals, the largest finite, infinities, quiet and signaling NaNs */
  addq(0, 0); addq(0, 0x8000000000000000ul); addq(0, 0x3fff000000000000ul); addq(0, 0xbfff000000000000ul);
  addq(~0ul, 0x7ffefffffffffffful); addq(0, 0x7fff000000000000ul); addq(0, 0xffff000000000000ul);
  addq(0, 0x7fff800000000000ul); addq(5, 0xffff800000000000ul); addq(1, 0x7fff000000000000ul); addq(0, 0x7fff400000000000ul);
  /* doubles: zeros, subnormals of either sign, the smallest normal, 1, the largest, infinities, NaNs quiet and signaling */
  addd(0); addd(0x8000000000000000ul); addd(1); addd(0x000ffffffffffffful); addd(0x8008000000000000ul);
  addd(0x0000000000123456ul); addd(0x0010000000000000ul); addd(0x3ff0000000000000ul); addd(0x7feffffffffffffful);
  addd(0x7ff0000000000000ul); addd(0xfff0000000000000ul); addd(0x7ff8000000000000ul); addd(0xfff8000000001234ul);
  addd(0x7ff0000000000001ul); addd(0x7ff4000000000000ul); addd(0xfff00000000abcdeul);
  /* floats: a subnormal (a normal double), zeros, an infinity */
  addf(1); addf(0x80000000u); addf(0x007fffffu); addf(0xff800000u);
  say("cmp-x87", cmpl(ncmp));
  say("cmp-f128", cmpq());
  say("narrow", narrow(from, to));
  say("widen", widen());
  return (int)(h & 0x7f);
}
