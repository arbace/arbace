/* Builtins and small forms the raiser left to cf2g before queue 863 (doc/core/SPEC.md §14.13), a program of bin/core-kernel
   cgo-sample: each run must equal ci's. __builtin_classify_type is its operand's class, the operand not evaluated (the largest
   reason over C's torture lists, 78 functions); __builtin_isgreater and its kin compare quietly, false beside a NaN, each
   operand evaluated once; a function's __func__ is the program's string; a block's extern declaration names the file's object,
   its declaration of a function emits nothing. The block's extern was plain and wrong before: a Go variable of the function's
   own, zero (a run of declared differed from ci's). The raiser's faults classify-float (a floating operand classed as a pointer)
   and block-extern (the static beside the object) break it (cgo-controls). */
#include <stdio.h>
#include <stdbool.h>

struct S { int a; };
union U { int a; float f; };
int shared = 5;
static int calls;
static double next(double d) { calls++; return d; }

static int classes(int i, char c, double d, float f, char *p, struct S s) {
  union U u = {3};
  bool b = i > 2;
  long double l = d;
  int unread = i;
  int k = __builtin_classify_type(i) + __builtin_classify_type(c) * 2 + __builtin_classify_type(d) * 3;
  k = k * 7 + __builtin_classify_type(f) + __builtin_classify_type(p) * 2 + __builtin_classify_type(s) * 3;
  k = k * 7 + __builtin_classify_type(u) + __builtin_classify_type(b) * 2 + __builtin_classify_type(l) * 3;
  k = k * 7 + __builtin_classify_type(1.5f) + __builtin_classify_type("x") + __builtin_classify_type(next(1));
  return k + __builtin_classify_type(unread) + u.a + calls;
}

static int quiet(double x, float y, double nan) {
  int r = __builtin_isgreater(x, y);
  r = r * 2 + __builtin_isgreaterequal(x, 2);
  r = r * 2 + __builtin_isless(next(x), next(y));
  r = r * 2 + __builtin_islessequal(y, y);
  r = r * 2 + __builtin_islessgreater(x, y);
  r = r * 2 + !__builtin_islessgreater(nan, x);
  r = r * 2 + !__builtin_isless(nan, nan);
  if (!__builtin_isgreaterequal(x, nan))
    r += 100;
  return r * 10 + calls;
}

static int wide(long double a, long double nan) {
  return __builtin_isgreater(a, 1.0L) + __builtin_isless(a, nan) * 2 + __builtin_islessgreater(a, 2) * 4 + __builtin_islessgreater(nan, a) * 8;
}

static const char *named(void) { return __func__; }

/* an object its own initializer names */
struct L { int v; struct L *next; };
static int itself(int k) {
  struct L x = {k, &x};
  return x.next->next->v;
}

/* the read before 863: 0 */
static int plain_extern(void) {
  extern int shared;
  return shared++;
}

static int declared(void) {
  extern int shared;
  int later(int);
  bool yes = true;
  return yes == true ? later(shared++) : 0;
}

/* a constant that decides nothing left out of a || (vet's redundant or); all ones stored in a bit-field */
struct M { unsigned long lo : 35, hi : 29; };
static struct M mask;
static int masks(int k) {
  if (sizeof(int) != 4 || sizeof(short) != 2 || k > 8)
    return 0;
  struct M *p = &mask;
  p->hi = -1ULL;
  unsigned long hi = p->hi, lo = p->lo;
  return hi == 0x1fffffff && sizeof(long) == 8 && lo == 0;
}

/* objects only sizeof names (not read: Go's declared and not used); a definition of no prototype (older), its arguments promoted
   and no more */
struct W { int a[3]; };
static int sized(int k) {
  unsigned long long i;
  struct W w;
  if (sizeof(i) != sizeof(char) * 8 || k > 8)
    return 0;
  return sizeof(i) + sizeof(w.a) + k;
}
/* a conditional that is a statement: nothing reads its value */
static int tally;
static void pick(int k) {
  k == 2 ? 0 : (tally += k, ++tally);
  k ? (tally = tally * 2) : tally++;
}
static int older(t, a, c, f)
  unsigned long long t;
  int a;
  signed char c;
  float f;
{
  return (a < 0) + (c < 0) * 2 + (t > 5) * 4 + (f == 0.1f) * 8;
}

int later(int v) { return v * 2 + shared; }

int main(void) {
  double nan = __builtin_nan("");
  struct S s = {1};
  printf("%d %d\n", classes(3, 'c', 2.5, 1.5f, "p", s), quiet(2.0, 1.5f, nan));
  printf("%d %d %s %d\n", wide(1.5L, nan), wide(2.0L, 0), named(), declared());
  printf("%d %d\n", masks(3), masks(9));
  unsigned u = 4294967295u, b = 200;
  pick(2), pick(5), pick(0);
  printf("%d %d %d\n", sized(3), older(7ull, u, b, 0.1f), tally);
  printf("%d %d %d\n", plain_extern(), shared, itself(9));
  return 0;
}
