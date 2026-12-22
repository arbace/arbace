/* Complex values taken plain (doc/core/SPEC.md §14.14, CR4b-Q30, and §14.15, Q38; queue task 863's largest reason left), a
   program of bin/core-kernel cgo-sample: its run is gcc 15.2's (cgo-complex.gcc). A complex double is Go's complex128, a complex float its complex64, with
   Go's own + - == and unary -, and C's * and / as functions (Go's * computes a complex64 in float64, its / is scaled); a complex
   integer or long double a Go struct of its parts. The raiser's faults cx-go-mul, cx-part, cx-div-int, cx-truth and cx-real break it
   (cgo-controls). */
#include <stdarg.h>
#include <stdio.h>

typedef _Complex double cd;
typedef _Complex float cf;
typedef _Complex long double cl;
typedef _Complex int ci;
typedef _Complex unsigned char cuc;
typedef _Complex long cll;
typedef _Complex unsigned cu;

/* a part's bits, a NaN's sign and payload aside (the machine's) */
static void part(double x) {
  union { double d; unsigned long u; } b = {x};
  if (x != x) printf(" nan"); else printf(" %lx", b.u);
}
static void showd(const char *s, cd z) { printf("%s", s); part(__real__ z); part(__imag__ z); printf("\n"); }
static void showi(const char *s, long re, long im) { printf("%s %ld %ld\n", s, re, im); }

static cd arith(cd a, cd b) { return (a + b) * (a - b) / (b + 1.0) - -a; }
static cf arithf(cf a, cf b) { return a * b + a / b; }
static cl arithl(cl a, cl b) { return (a * b - a / b) + -b; }
static ci arithi(ci a, ci b) { return (a * b - a) + -b; }
static ci divi(ci a, ci b) { return a / b; }
static cuc narrow(cuc a, cuc b) { cuc c = a * b; c += a; return c / b; }
static cll wide(cll a, cll b) { return a / b * 3L; }
static cu uns(cu a, cu b) { return a / b - b; }

/* a real operand, an integer, a mixed type, the conjugate */
static cd mixed(cd z, int i, float f) { return (z + i) * f + ~z - 2.5i; }
static cd widen(cf z, ci n) { cd r = z; r += n; return r; }
static int narrowed(cd z) { int n = z; float f = z; ci k = z; _Bool b = z; return n + (int)f * 10 + __imag__ k * 100 + b * 1000; }

/* parts as places: a local's, a member's, an element's with an index of effects, a pointer's */
struct pair { int tag; cd z; ci n[2]; };
static cd parts(double x) {
  cd z;
  __real__ z = x;
  __imag__ z = x + 1;
  __real__ z += __imag__ z;
  (__imag__ z)++;
  __imag__ z++;
  return z;
}
static double members(struct pair p, int i) {
  cf a[3] = {1.0f, 2.0fi, 3.0f + 4.0fi};
  __imag__ p.z = 7;
  __imag__ p.n[i++] = 5;
  __real__ a[i] -= 9;     /* not a[i++]: gcc 15.2 evaluates the part's operand twice in a compound assignment, ci once */
  i++;
  a[0] *= a[2];
  return __real__ p.z + __imag__ p.z + __imag__ p.n[0] + __real__ a[1] + __imag__ a[1] * 100 + __real__ a[0] + i * 1000;
}
static void through(cd *p, cf *q, ci *r) {
  *p *= *q;
  __imag__ *p = -__real__ *p;
  p[1] = *p + 1;
  __real__ r[1] = __imag__ r[0]--;
  *q = ~*q;
}

/* __real__ and __imag__ of a value, and of a real operand (0 after its effects) */
static int calls;
static cd made(double x) { calls++; return x + 1.0i; }
static double values(double x, int i) {
  double r = __real__ made(x) + __imag__ (made(x) * 2.0i) * 10;
  r += __real__ x + __imag__ x;
  return r + __imag__ (i++) + i;
}

/* a constant of effects beside a real operand read first; the part of a cast, a cast-expression its operand */
static cd added(double r) { return r + (calls++, 1i); }
static cd taken(double r) { return r - ({ calls++; 3.0i; }); }
static double cast_parts(double x, cd z) { return __imag__ (cd)(x) + __real__ (ci)(z + x) * 10 + __imag__ (cf)z; }

/* truth, comparisons, a conditional */
static int truth(cd z, ci n, cl l) {
  int r = 0;
  if (z) r |= 1;
  if (!n) r |= 2;
  if (l && z) r |= 4;
  if (z == 1.0i) r |= 8;
  if (n != 2i) r |= 16;
  while (n) { r += 32; n -= 1i; }
  z = z ? z : 3.0;
  return r * 10 + (int)__real__ (r & 1 ? z : z + 1);
}

/* ++ and -- step the real part by 1, a postfix one's value the old one */
static cd steps(cd z, ci n) {
  cd a = z++;
  cd b = --z;
  z--;
  n--;
  return a * 100 + b * 10 + ++z + ++n + n;
}

/* a real operand stays real: an imaginary -0 is kept, an infinity's other part is no NaN; narrow parts stay narrow */
static void reals(cd z, cf f, cl l, double r) {
  showd("z+r", z + r); showd("r+z", r + z); showd("z-r", z - r); showd("r-z", r - z);
  showd("z*r", z * r); showd("r*z", r * z); showd("z/r", z / r); showd("r/z", r / z);
  showd("f+1", f + 1); showd("1.0-f", 1.0 - f); showd("l*3", l * 3); showd("2-l", 2 - l); showd("r/l", r / l);
  cd a = ++z, b = z--; z += r; showd("steps", a); showd("steps", b); showd("steps", z);
  z *= r; z -= 1; showd("compound", z); r += z; r *= f; showd("onto a real", r);
  f /= 3; l += 1u; showd("f/3", f); showd("l+1", l);
}
static long sizes(cuc a, cuc b, _Complex signed char c, _Complex signed char d) {
  cuc q = a / b; _Complex signed char e = c / d;
  return __real__ q + __imag__ q * 1000 + (int)sizeof(a / b) * 1000000 + (__real__ e + 200) * 10000000L + __imag__ e;
}

/* statics: constants, zeros; an address-taken local; a union; a goto over a declaration */
static cd table[3] = {1.0 + 2.0i, -1.0i};
static cf unit = 1.0fi;
static ci counted = 3 + 4i;
static cd statics(int i) {
  static cd sum = 0.5;
  table[i] += unit;
  counted += i;
  unit = -unit;
  return sum += table[i] * counted;
}
static cd escaped(cd z, ci n) {
  cd w[2] = {z};
  cf f = 2;
  union { cd z; double d[2]; } u;
  through(w, &f, &(ci){7});
  u.z = w[0] + w[1] + f;
  if (n) goto out;
  cd late = 5;
  u.z += late;
out:
  return u.d[0] + u.d[1] * 1.0i;
}

/* passed and returned through a pointer, through ci, in a struct, as a variable argument */
struct wrap { char c; cf f; cl l; };
static struct wrap wrapped(cf f, cl l) { struct wrap w = {1, .l = l, .f = f}; return w; }
static cd summed(int n, ...) {
  va_list ap;
  cd s = 0;
  va_start(ap, n);
  while (n--) s += va_arg(ap, cd) + va_arg(ap, ci) + va_arg(ap, cl);
  va_end(ap);
  return s;
}
static cd applied(cd (*f)(cd, cd), cd z) { return f(z, ({ cd t = z; t * t; })); }

int main(void) {
  double inf = __builtin_inf(), z0 = 0.0;
  ci two[2] = {5 + 6i, 0};
  cd z[2] = {1.5 - 2.25i, 0};
  cf f = 0.1f + 0.7fi;
  showd("arith", arith(1.1 + 2.3i, -0.7 + 0.9i));
  showd("edge", arith(inf + 1.0i, 2.0 + 3.0i));
  showd("zero", (1.0 + 1.0i) / (z0 + 0.0i));
  showd("large", (1e200 + 1e200i) / (z0 + 1e200 + 1e200i));
  showd("arithf", arithf(0.1f + 0.3fi, 1.7f - 0.9fi));
  showd("arithf", arithf(16777217.0f + 3.3fi, 5.1f + 16777219.0fi));
  showd("arithl", arithl(0.1 + 0.3i, 1.7 - 0.9i));
  { ci n = arithi(3 + 4i, 5 - 7i); showi("arithi", __real__ n, __imag__ n); }
  { ci n = divi(-20 + 31i, 3 - 7i) + divi(9 + 8i, -4 + 1i) * 100 + divi(-20 + 31i, -4 + 9i) * 10000; showi("divi", __real__ n, __imag__ n); }
  { cuc n = narrow(200 + 100i, 3 + 5i); showi("narrow", __real__ n, __imag__ n); }
  { cll n = wide(123456789012 - 5i, 77 + 3i); showi("wide", __real__ n, __imag__ n); }
  { cu n = uns(4000000000u + 7i, 3 + 1i); showi("uns", __real__ n, __imag__ n); }
  showd("mixed", mixed(1.5 + 2i, 3, 0.25f));
  showd("widen", widen(f, two[0]));
  printf("narrowed %d %d\n", narrowed(3.75 + 2.5i), narrowed(0.25i));
  showd("parts", parts(1.25));
  printf("members %g\n", members((struct pair){1, 2.0 + 3.0i, {1 + 1i}}, 0));
  through(z, &f, two);
  showd("through", z[0]); showd("through", z[1]); showd("through", f);
  showi("through", __real__ two[1], __imag__ two[0]);
  printf("values %g", values(2.5, 4)); printf(" %d\n", calls);
  showd("added", added(2)); showd("taken", taken(2)); printf("cast_parts %g %d\n", cast_parts(2.5, 1.5 + 2i), calls);
  printf("truth %d %d %d\n", truth(1.0i, 2i, 1.0), truth(0, 0, 0), truth(4.0, 3i, 2.0i));
  showd("steps", steps(2.5 - 1.0i, 4 + 1i));
  { cd m = __builtin_copysign(0.0, -1.0); __imag__ m = -0.0; showd("neg", -m); m--; showd("minus", m); }
  showd("statics", statics(0)); showd("statics", statics(1)); showd("statics", statics(2));
  showd("escaped", escaped(1.0 + 2.0i, 0)); showd("escaped", escaped(1.0 + 2.0i, 1i));
  { struct wrap w = wrapped(f, 2.5 + 1.0i); showd("wrap", w.f + w.l); }
  showd("summed", summed(2, (cd)1.5i, two[0], (cl)2.0, z[0], (ci)3, (cl)1.0i));
  showd("applied", applied(arith, 0.5 + 0.25i));
  showd("signs", -(0.0 + 0.0i)); showd("signs", ~(cd)unit * -0.0); showi("signs", __real__ -two[0], __imag__ ~two[0]);
  { cd m = 1.0; __imag__ m = -0.0; cf g = m; cl k = m; reals(m, g, k, 2.5); __real__ m = inf; __imag__ m = 1; reals(m, 3.0f - 0.5fi, k, -2); }
  printf("sizes %ld %ld\n", sizes(44 + 120i, 3 + 5i, 90 + 5i, -128 + 3i), sizes(250 + 7i, 9 + 2i, -100 + 77i, 5 - 128i));
  showd("libc", __builtin_conj(z[0]) + __builtin_cabs(3.0 + 4.0i));
  return 0;
}
