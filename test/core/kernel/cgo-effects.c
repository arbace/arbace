/* An operand of constant value and of effects, `(i++, 2) * 3`: the effect stays and the value follows (doc/core/SPEC.md §14.15, the
   review's round), a program of bin/core-kernel cgo-sample: its run is gcc 15.2's (cgo-effects.gcc). Each row prints a value and
   what the effects made of i. CGO_FAULT const-effect breaks it. */
#include <stdio.h>

typedef _Complex double cd;
typedef _Complex int ci;
static int i;
static int in(void) { i += 10; return i; }
static void row(const char *what, double v) { printf("%s %g i=%d\n", what, v, i); i = 0; }
static void crow(const char *what, cd v) { printf("%s %g %g i=%d\n", what, __real__ v, __imag__ v, i); i = 0; }

/* whole numbers */
static int times(void) { return (i++, 2) * 3; }
static int minus(void) { return 7 - (i++, 2); }
static int over(void) { return 7 / (i++, 2) + 7 % (i++, 4); }
static int negated(void) { return -(i++, 2) + ~(i++, 2); }
static int shifted(void) { return (i++, 2) << (i++, 3); }
static int truths(void) { return ((i++, 2) < 3) + !(i++, 2) + ((i++, 0) || (i++, 5)) + ((i++, 1) && 1); }
static int narrowed(void) { return (signed char)(i++, 300) + (_Bool)(i++, 2.5); }
static int chosen(void) { return (i++, 1) ? (i++, 4) : 5; }
static int elvis(void) { return ((i++, 0) ?: (i++, 6)) + ((i++, 7) ?: 8); }
static int element(void) { int a[3] = {1, 2, 3}; return a[(i++, 1) + 1] + a[(in(), 0)]; }
static int nested(void) { return ((i++, 2), (in(), 3)) * (i++, 4); }
static int counted(void) { int n = 0; while ((i++, 1)) if (++n == 3) break; for (; (i++, 0);) n = 9; return n; }
static int picked(void) { switch ((i++, 2)) { case 1: return 5; case 2: return 6; } return 7; }
static __int128 wide(void) { return (i++, (__int128)2) * 3; }
static int expected(void) { return __builtin_expect((i++, 1), 1) ? 3 : 4; }
static long stmt(void) { return ({ i++; 2; }) * 3L + ({ int k = i++; (void)k; 5; }); }

/* floating */
static double called(void) { return (in(), 2.0) * 3.0; }
static double divided(void) { return 3.0 / (i++, 2.0) - -(i++, 2.0); }
static float single(void) { return (i++, 0.1f) * 3.0f + (i++, 2.0) * 3; }
static double mixed(void) { return (i++, 2) * 3.0 + (double)((i++, 2) * 3); }
static int compared(void) { return (i++, 2.0) * 3.0 > 5.0 ? 1 : 2; }
static int tested(void) { if ((i++, 2.0) * 3.0) return 1; return 0; }
static double compound(double d) { d *= (i++, 2.0) * 3.0; d -= (i++, 1); return d; }
static double extended(void) { return (double)((i++, 2.0L) * 3.0L + (i++, 1)); }
#define LOG(x) (in(), (x))
static double logged(double x) { return x * (LOG(2.0) * 0.5) + (LOG(1.0) - LOG(0.5)); }
static void unused(void) { (void)((i++, 2.0) * 3.0); (i++, 2) + 3; }
static int passed(int a, double b) { return a * 10 + (int)b; }

/* complex */
static cd real_of(void) { return __real__ (i++, 1i) + __imag__ (i++, 3i); }
static cd less(void) { return (i++, 2) - 1i; }
static cd product(void) { return (i++, 2i) * (i++, 3i); }
static cd quotient(void) { return (i++, 2i) / (i++, 4.0) + -(i++, 1i); }
static cd added(double r) { return r + (i++, 1i); }
static cd taken(double r) { return r - ({ i++; 3.0i; }); }
static cd late(cd z) { return z + (i++, 2.0); }
static cd whole(ci n) { return n * (i++, 2i) + (i++, 1); }
static int alike(cd z) { return (z == (i++, 2i)) + ((i++, 1i) != 1i) * 2; }

int main(void) {
  row("times", times()); row("minus", minus()); row("over", over()); row("negated", negated()); row("shifted", shifted());
  row("truths", truths()); row("narrowed", narrowed()); row("chosen", chosen()); row("elvis", elvis()); row("element", element());
  row("nested", nested()); row("counted", counted()); row("picked", picked()); row("wide", wide()); row("expected", expected());
  row("stmt", stmt()); row("called", called()); row("divided", divided()); row("single", single()); row("mixed", mixed());
  row("compared", compared()); row("tested", tested()); row("compound", compound(2)); row("extended", extended());
  row("logged", logged(2)); unused(); row("unused", 0); row("passed", passed((i++, 4), (in(), 2)));
  crow("real_of", real_of()); crow("less", less()); crow("product", product()); crow("quotient", quotient()); crow("added", added(2));
  crow("taken", taken(2)); crow("late", late(1i)); crow("whole", whole(3 + 1i)); row("alike", alike(2i));
  return 0;
}
