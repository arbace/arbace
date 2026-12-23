/* c2r's long double (queue 818, 818-D1): x87's 80-bit extended in software, as ci's q80 (crt's wide.ae), its bits a u128.
   Arithmetic rounded once to 64 bits, conversions to and from the integers and the binary formats, comparisons with NaN,
   infinities, subnormals, the classification builtins inline, a struct's and an array's member, a static's constant, a
   constant expression the checker folds (in x87's format, exact and rounded once, as gcc and ci's builder fold it: item
   481), and the program's own variadic function reading one through `...` as words; musl's fabsl and copysignl inline as
   their bit operations, gcc's fabs and signbit builtins too (the sign bit cleared or read: -0's). Each line prints through
   double or an integer: printf's %Lf would hand a long double to C's `...`, refused c2r-wide by name
   (c2r-ldouble-refusals.c). gcc 15.2 on x86-64 prints this file's lines at -O0 and -O2 (item 481, the queue's
   data/c481), but for `class`: __builtin_signbit's nonzero value is 512 at -O0 (x87's sign read from fxam's status word), 1
   at -O2 and in ci, so the line prints its truth (!!). */
#include <math.h>
#include <stdarg.h>
#include <stdio.h>

struct acc { int n; long double sum; long double hist[3]; };

static long double third = 1.0L / 3;        /* the checker's value, in x87's format: aaaaaaaaaaaaaaab 3ffd (item 481) */
static long double tenth = 0.1L;            /* the decimal rounded once to 64 bits */
static const long double neg = -2.5L;

static unsigned long long bits_lo(long double x) { unsigned long long w[2]; __builtin_memcpy(w, &x, 16); return w[0]; }
static unsigned bits_hi(long double x) { unsigned long long w[2]; __builtin_memcpy(w, &x, 16); return (unsigned)(w[1] & 0xffff); }

static void show(const char *what, long double x) {
  printf("%-10s %016llx %04x %.17g\n", what, bits_lo(x), bits_hi(x), (double)x);
}

static long double total(int n, ...) {
  va_list ap;
  long double s = 0;
  va_start(ap, n);
  for (int i = 0; i < n; i++) s += va_arg(ap, long double);
  va_end(ap);
  return s;
}

static long double twice(long double x) { return x + x; }

int main(void) {
  struct acc a = { 0, 0, { 0 } };
  for (int i = 1; i <= 16; i++) { a.sum += i; a.n++; }
  a.hist[0] = a.sum; a.hist[1] = -a.sum; a.hist[2] = a.sum / 7;
  show("sum", a.sum);
  show("hist2", a.hist[2]);
  show("third", third);
  show("tenth", tenth);
  show("tenth*10", tenth * 10);
  show("neg", neg);

  volatile int three = 3;
  long double t = 1.0L / three;
  show("t", t);
  printf("t*3==1 %d third==t %d\n", t * 3 == 1.0L, third == t);

  /* the integers: exact to 64 bits, rounded once beyond; back by truncation, the low bits beyond */
  long long ll = -9223372036854775807LL - 1;
  unsigned long long ull = 18446744073709551615ULL;
  __int128 big = ((__int128)1 << 100) + 12345;
  show("ll", ll);
  show("ull", ull);
  show("big", big);
  /* (int)(h * 1e6L) and huge's conversions are out of range: undefined in C (C17 6.3.1.4p1), but the kernel's and libm's
     code meets them, and gcc 15.2 gives x87's answer at -O0 and -O2 alike (fistp's integer indefinite -2^(w-1); the unsigned
     64-bit sequence's 0 past 2^64), as ci's (doc/c/SPEC.md, "Floating to integer conversions"): pinned so (main's default,
     item 481; built, not ruled by the user) */
  long double h = 12345.75L;
  printf("to int %lld %llu %d %d\n", (long long)-h, (unsigned long long)h, (int)(h * 1e6L), (signed char)h);
  long double huge = 1e30L;
  printf("huge to ints %lld %llu\n", (long long)huge, (unsigned long long)huge);

  /* the binary formats: one rounding each way */
  double d = 0.1;
  float f = 0.1f;
  show("from d", d);
  show("from f", f);
  long double one = three - 2;                    /* not a constant: no fold through a double */
  long double fine = one + 0x1p-60L;
  printf("narrow %.17g %.9g %d\n", (double)fine, (float)fine, (double)fine == 1.0);
  long double tie = one + 0x1p-53L + 0x1p-63L;    /* just above double's tie: rounded up once */
  long double even = one + 0x1p-53L;              /* double's tie: to even, down */
  printf("tie %.17g %.17g %.9g\n", (double)tie, (double)even, (float)(one + 0x1p-24L + 0x1p-40L));

  /* the specials */
  long double inf = __builtin_infl(), nan = __builtin_nanl(""), z = 0.0L, nz = -0.0L;
  long double tiny = 0x1p-16440L;                 /* subnormal */
  show("inf", inf);
  show("nan", nan);
  show("nz", nz);
  show("tiny", tiny);
  show("tiny/2", tiny / 2);
  show("inf-inf", inf - inf);
  show("0/0", z / z);
  show("1/nz", 1 / nz);
  show("max*2", 1.18973149535723176502e+4932L * 2);
  printf("cmp %d %d %d %d %d %d\n", nan == nan, nan != nan, nan < 1, z == nz, inf > 1e4000L, -inf < neg);
  printf("class %d %d %d %d %d %d\n", __builtin_isinfl(inf), __builtin_isnanl(nan), __builtin_isinf(-inf),
         !!__builtin_signbitl(nz), !!__builtin_signbit(neg), __builtin_isnormal(tiny));
  show("fabs", __builtin_fabsl(neg));
  show("fabs nz", __builtin_fabsl(nz));
  show("fabsl", fabsl(nz));                 /* musl's: the sign bit cleared */
  show("copysign", copysignl(2.0L, nz));
  show("copysign2", __builtin_copysignl(nan, -1.0L));
  printf("bool %d %d %d\n", !z, !nan, nz ? 1 : 2);

  /* updates, a function pointer, ... */
  long double u = 2.5L;
  u++; u *= 3; u -= 0.25; --u; u /= 4;
  show("u", u);
  long double (*fp)(long double) = twice;
  show("fp", fp(u));
  show("total", total(3, 1.5L, a.sum, -0.25L));

  /* the checker's folds of a comparison, a conversion and `!` of long double constants (as ci's builder takes them: 818's
     review, H1); an out-of-range conversion of a constant is folded by none (-ftrapping-math, queue 814): it runs, as huge's */
  printf("c cmp %d %d %d %d %d %d\n", 0.1L * 1 == 0.1L, 1.0L / 3 * 3 == 1.0L, (0.1L + 0) != 0.1L, 0.1L * 1 < 0.1L,
         (long double)0.1 == 0.1L, 0.1L == 0.1);
  printf("c int %d %lld %llu %d %d\n", (int)1e30L, (long long)1e30L, (unsigned long long)-1.0L, (int)(0.1L * 30),
         !(0.1L - 0.1L));
  printf("c dbl %.17g %.9g\n", (double)(1.0L / 3), (float)(0.1L * 3));
  return 0;
}
