/* c2r's _Complex (queue 818, 818-D2): a complex value a #[repr(C)] struct of its two parts, its operators ci's builder's
   (gcc -O0's formulas, the parts in their type: float's rounded to float, long double's x87, an integer part wrapping),
   GNU's __real__, __imag__ (lvalues too) and ~ (the conjugate), GNU's complex integer types, musl's creal, cimag and conj
   inline, a struct's and an array's member, a static's constant, the program's own functions and its own `...`. Each part
   prints through double or long long: printf's `...` takes no complex value (refused c2r-wide by name). */
#include <complex.h>
#include <stdarg.h>
#include <stdio.h>

struct pt { char tag; double _Complex z; float _Complex w[2]; };

static double _Complex unit = 1.0 + 0.0i;
static _Complex int gauss = 3 + 4i;

static void show(const char *what, double _Complex z) { printf("%-8s %.17g %.17g\n", what, creal(z), cimag(z)); }
static void showl(const char *what, long double _Complex z) { printf("%-8s %.17g %.17g\n", what, (double)__real__ z, (double)__imag__ z); }
static void showi(const char *what, long long _Complex z) { printf("%-8s %lld %lld\n", what, __real__ z, __imag__ z); }

static double _Complex mul(double _Complex a, double _Complex b) { return a * b; }
static float _Complex conjf_own(float _Complex x) { return ~x; }

static double _Complex sum(int n, ...) {
  va_list ap;
  double _Complex s = 0;
  va_start(ap, n);
  for (int i = 0; i < n; i++) s += va_arg(ap, double _Complex);
  va_end(ap);
  return s;
}

int main(void) {
  double _Complex z = 1.0 + 2.0 * I;
  double _Complex w = mul(z, 3.0 - 1.0i);
  show("w", w);
  show("w/z", w / z);
  show("z-w", z - w);
  show("-z", -z);
  show("~z", ~z);
  show("conj", conj(w));
  show("unit", unit);
  show("1/0", 1.0 / (0.0 + 0.0i));          /* ci's naive formula: NaN parts, not __divdc3's infinity */

  float _Complex f = (float _Complex)w / 3;
  show("f", f);
  show("own conj", conjf_own(f));
  printf("crealf %.9g cimagf %.9g\n", crealf(f), cimagf(f));

  long double _Complex l = 1.0L / 3 + 2.0Li;
  volatile int three = 3;
  l = l * three - 1.0L / three;
  showl("l", l);
  showl("l*l", l * l);
  showl("l/z", l / z);

  _Complex int gi = gauss * gauss;
  long long _Complex gl = gi;
  _Complex signed char gc = 100 + 100i;
  gc = gc * gc;
  showi("gauss^2", gl);
  showi("gc", gc);
  showi("-gi", -gi);

  /* the parts as lvalues, conversions, conditions, comparisons */
  __real__ z = 5.0;
  __imag__ z += 0.5;
  show("z", z);
  double re = z;                             /* the real part */
  _Bool nz = 0.0 + 1.0i;                     /* nonzero */
  printf("re %.17g nz %d eq %d ne %d cond %d\n", re, nz, z == z, w != w, (0.0 + 0.0i) ? 1 : 2);

  struct pt p = { 'x', z, { f, 2.0f } };
  p.w[1] *= p.w[0];
  __imag__ p.w[0] = -1.0f;
  show("p.z", p.z);
  show("p.w0", p.w[0]);
  show("p.w1", p.w[1]);
  show("sum", sum(3, z, w, (double _Complex)2.5));
  return 0;
}
