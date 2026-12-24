/* What a floating conversion raises on ci and on the evaluator, before the passes and after them (op-fcv-1223; flat-sample and
   passes-sample): FE_INVALID for a signaling NaN converted; none for a move, a constant, the look at a sign or a number. twice: the
   flags cleared between two of the same conversion, which cse must not share (control cse-fenv). fcv-flags.nodes is bin/ci nodes'
   program of it, what main reaches; fcv-flags.core arbace.kernel.cstruct/flat-text's. gcc 15.2 -O0: 0. Status 0, or the first
   line that differs. */
extern int feclearexcept(int), fetestexcept(int);
union f { unsigned u; float f; }; union d { unsigned long u; double d; }; union h { unsigned short u; _Float16 h; };
static int n;
static int bad(int inv) { n++; int e = fetestexcept(1); feclearexcept(1); return !!e != inv; }
static int twice(double d) {
  double x = -(double)(float)d; feclearexcept(1);
  double y = -(double)(float)d; int e = fetestexcept(1); feclearexcept(1);
  return e && x != x && y != y;
}
int main(void) {
  volatile union f f, g; volatile union d d, r; volatile union h h;
  f.u = 0xffa12345; d.u = 0x7ff4123456789abc; h.u = 0x7d23; feclearexcept(1);
  r.d = f.f; if (bad(1) || r.u != 0xfffc2468a0000000) return n;
  g.f = d.d; if (bad(1) || g.u != 0x7fe091a2) return n;
  r.d = h.h; if (bad(1) || r.u != 0x7ffc8c0000000000) return n;
  g.f = h.h; if (bad(1) || g.u != 0x7fe46000) return n;
  h.h = f.f; if (bad(1) || h.u != 0xff09) return n;
  g.f = f.f; if (bad(0) || g.u != 0xffa12345) return n;
  r.d = __builtin_nansf("0x1234"); if (bad(0) || r.u != 0x7ff8024680000000) return n;
  g.u = __builtin_signbit(f.f) != 0; if (bad(0) || g.u != 1) return n;
  r.d = 1.5f; g.f = r.d; if (bad(0) || g.u != 0x3fc00000) return n;
  n++; if (!twice(d.d)) return n;
  return 0;
}
