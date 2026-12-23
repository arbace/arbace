/* A conversion between two floating formats is an operation (C's Annex F, IEEE 754's convertFormat): of a signaling NaN it gives a
   quiet one and raises FE_INVALID, as x86-64's cvtss2sd and cvtsd2ss and libgcc's routines do, where a copy at one type keeps the
   bits and raises nothing. ci's float is held as a double, and a float made double had no node of its own: the NaN arrived
   signaling (op-fcv-1223). A constant is folded so, with no flag; signbit looks at the sign alone; a double's payload stays at the
   top of _Float128's. Checks itself: 0, or the number of the first line that differs. The flag is checked with FLAGS defined, as
   test/core/kernel/c-snan-conv.c and test/core/kernel/fcv/ have it: cgo's printed Go raises none for a double's operation. */
#include <fenv.h>
#include <stdarg.h>
#include <string.h>
typedef unsigned long u64;
static int n;
static u64 bd(double d) { u64 u; memcpy(&u, &d, 8); return u; }
static unsigned bf(const volatile float *f) { unsigned u; memcpy(&u, (const void *)f, 4); return u; }
static u64 va(int k, ...) { va_list a; va_start(a, k); double d = va_arg(a, double); va_end(a); return bd(d); }
static u64 par(double d) { return bd(d); }
static double ret(volatile float *f) { return *f; }
struct s { double d; };
#ifndef C2R
static double cd = __builtin_nansf("0x1234"); static float cf = __builtin_nans("");
static float c32 = (_Float32)__builtin_nansf("0x1234"); static double cn = -__builtin_nansf("0x1234"), c64 = (_Float64)__builtin_nans("0x1234");
#endif
#ifdef FLAGS
#define INVALID(inv) (!!fetestexcept(FE_INVALID) != inv)
#else
#define INVALID(inv) 0
#endif
#define CHECK(x, want, inv) { n++; feclearexcept(FE_ALL_EXCEPT); u64 r = (x); if (r != (want) || INVALID(inv)) return n; }
int main(void) {
  volatile float f, g; volatile double d;
  unsigned sf = 0xffa12345; u64 sd = 0x7ff4123456789abc; 
  memcpy((void *)&f, &sf, 4); memcpy((void *)&d, &sd, 8);
  CHECK(bd((double)f), 0xfffc2468a0000000, 1)
  CHECK(par(f), 0xfffc2468a0000000, 1)
  CHECK(va(1, f), 0xfffc2468a0000000, 1)
  CHECK(bd(ret(&f)), 0xfffc2468a0000000, 1)
  CHECK(bd((struct s){ f }.d), 0xfffc2468a0000000, 1)
  CHECK(bd(n ? f : 1.0), 0xfffc2468a0000000, 1)
  CHECK(bd(-f), 0x7ffc2468a0000000, 1)
  CHECK(bd(f + 1.0), 0xfffc2468a0000000, 1)
  CHECK((g = (float)d, bf(&g)), 0x7fe091a2, 1)
  /* test/core/exe/snanconv.nodes is this made with EXE: an executable of the core has no _Float16, and its copy of a signaling
     NaN keeps the bits but raises FE_INVALID, a named limit (test/core/exe/limits.c's line copy) */
#ifndef EXE
  CHECK((g = f, bf(&g)), 0xffa12345, 0)
#else
  n++; if (g = f, bf(&g) != 0xffa12345) return n;
#endif
#ifndef EXE
  volatile _Float16 h; unsigned short sh = 0x7d23; memcpy((void *)&h, &sh, 2);
  CHECK(bd((double)h), 0x7ffc8c0000000000, 1)
  CHECK((g = h, bf(&g)), 0x7fe46000, 1)
  h = 2.5f;
  CHECK(bd(h), 0x4004000000000000, 0)
#endif
#ifndef C2R
  CHECK(bd(cd), 0x7ff8024680000000, 0)
  CHECK(bf(&cf), 0x7fc00000, 0)
  CHECK(bf(&c32), 0x7f801234, 0)
  CHECK(bd(c64), 0x7ff0000000001234, 0)
  CHECK(bd(cn), 0xfff8024680000000, 0)
  CHECK(bd((double)__builtin_nansf("")), 0x7ff8000000000000, 0)
  CHECK(bd(__builtin_nansf("0x1234")), 0x7ff8024680000000, 0)
  /* two names of one format are no conversion */
#ifndef EXE
  CHECK((g = (_Float32)__builtin_nansf("0x1234"), bf(&g)), 0x7f801234, 0)
#else
  n++; if (g = (_Float32)__builtin_nansf("0x1234"), bf(&g) != 0x7f801234) return n;
#endif
  CHECK(bd((_Float64)__builtin_nans("0x1234")), 0x7ff0000000001234, 0)
  CHECK(bd((_Float32x)__builtin_nans("0x1234")), 0x7ff0000000001234, 0)
  CHECK(bd((double)-__builtin_nansf("0x1234")), 0xfff8024680000000, 0)
  /* the payload that has the bits of none */
  CHECK((g = __builtin_nans("0x4000000000000"), bf(&g)), 0x7fe00000, 0)
  CHECK(bd(__builtin_nansf("0x200000")), 0x7ffc000000000000, 0)
#endif
#ifndef EXE
  CHECK(!!__builtin_signbit(f), 1, 0)
  CHECK(!!__builtin_signbitf(f), 1, 0)
  _Float128 q; u64 w[2]; long double l = (_Float64x)__builtin_nansl("0x12345"); _Float64x x = __builtin_nansl("0x12345");
  CHECK((memcpy(w, &l, 10), w[0]), 0x8000000000012345, 0)
  CHECK((memcpy(w, &x, 10), w[0]), 0x8000000000012345, 0)
  /* its flag not checked: ci raises it for a long double constant converted, a named difference (SPEC 12.4) */
  n++; if (q = __builtin_nansl("0x12345"), memcpy(w, &q, 16), w[1] != 0x7fff800000000002) return n;
  CHECK(w[0], 0x468a000000000000, 0)
  CHECK((q = d, memcpy(w, &q, 16), w[1]), 0x7fffc123456789ab, 1)
  CHECK(w[0], 0xc000000000000000, 0)
  CHECK((q = f, memcpy(w, &q, 16), w[1]), 0xffffc2468a000000, 1)
#endif
  f = 1.5f; d = 0.1;
  CHECK(bd(f), 0x3ff8000000000000, 0)
  CHECK((g = (float)d, bf(&g)), 0x3dcccccd, 0)
  return 0;
}
