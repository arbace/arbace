/* Calls through function pointers in natively called frames (queue 832, doc/core/BACKEND-PILOT.md §21): a C program built
   without musl (CI_NO_MUSL=1 bin/ci nodes) into native-fptr.nodes, raised into native-fptr.core (arbace.kernel.cstruct/
   flat-text, unit name native-fptr); its output through write(2). core.call-indirect to functions with a native entry
   (integer, double, float and long double ones, an aggregate's), chosen at run time from a table in the statics and from
   parameters; recursion through a pointer; targets with no native entry (a variadic function's, a setjmp's prompt's) and a
   native of ci (__syscall3) through pointers, their calls the evaluator's steps. bin/core-kernel native-sample runs it on the
   evaluator, against native-fptr.out (its output and status), and natively, against the evaluator's run. */
long __syscall3(long, long, long, long);
typedef long sjbuf[8];
int setjmp(sjbuf);
static void say(const char *tag, unsigned long v) {
  char b[48];
  int k = 0;
  while (*tag) b[k++] = *tag++;
  b[k++] = ' ';
  for (int i = 60; i >= 0; i -= 4) b[k++] = "0123456789abcdef"[(v >> i) & 15];
  b[k++] = '\n';
  __syscall3(1, 1, (long)b, k);
}
static unsigned long dbits(double d) { union { double d; unsigned long u; } x; x.d = d; return x.u; }

static long add(long a, long b) { return a + b; }
static long sub(long a, long b) { return a - b; }
static long mul(long a, long b) { return a * b; }
static long mix(long a, long b) { return (a ^ b) * 3 + (a >> 2); }
static long (*const ops[4])(long, long) = { add, sub, mul, mix };
static long fold(long (*f)(long, long), long n) { long h = 1; for (long i = 1; i <= n; i++) h = f(h, i) & 0xffffffffff; return h; }

static double dhalf(double x) { return x * 0.5; }
static double dsq(double x) { return x * x - 1.0; }
static double dapply(double (*g)(double), double x, int n) { for (int i = 0; i < n; i++) x = g(x) + 0.25; return x; }
static float fscale(float x, float y) { return x * y + 0.1f; }
static float fapply(float (*g)(float, float), float x) { for (int i = 0; i < 10; i++) x = g(x, 1.5f); return x; }
static long double ltw(long double v) { return v + v / 3; }
static long double lapply(long double (*g)(long double), long double x) { for (int i = 0; i < 8; i++) x = g(x); return x; }

/* recursion through a pointer */
static long fibp(void *self, long n) {
  long (*f)(void *, long) = (long (*)(void *, long))self;
  return n < 2 ? n : f(self, n - 1) + f(self, n - 2);
}

struct P { long a, b, c; };
static long psum(struct P p, long k) { return p.a * k + p.b - p.c; }

/* targets with no native entry: a variadic function, a setjmp's prompt; ci's own native */
static long vfirst(long n, ...) { return n * 5; }
static sjbuf jb;
static long jumpy(long a, long b) { if (setjmp(jb) == 0) return a + b + 1; return -1; }

int main(void) {
  unsigned long h = 0;
  for (int i = 0; i < 40; i++) h = h * 31 + ops[i & 3](i * 1000003, i + 7);
  say("table", h);
  h = 0;
  for (int k = 0; k < 4; k++) h = h * 31 + fold(ops[k], 25);
  say("fold", h);
  say("dapply", dbits(dapply(dhalf, 3.0, 20)) ^ dbits(dapply(dsq, 0.5, 6)));
  say("fapply", dbits(fapply(fscale, 0.75f)));
  union { long double l; unsigned long m[2]; } u;
  u.m[1] = 0; u.l = lapply(ltw, 1.5L);
  say("lapply", u.m[0] ^ (u.m[1] & 0xffff));
  say("fib", (unsigned long)fibp((void *)fibp, 18));
  long (*pp)(struct P, long) = psum;
  struct P p = { 3, 4, 5 };
  h = 0;
  for (int i = 0; i < 10; i++) { p.a += i; h = h * 31 + pp(p, i); }
  say("agg", h);
  long (*v)(long, ...) = vfirst;
  long (*j)(long, long) = jumpy;
  long (*w)(long, long, long, long) = __syscall3;
  h = 0;
  for (int i = 0; i < 6; i++) h = h * 31 + v(i, 1, 2) + j(i, 2) + fold(i & 1 ? jumpy : add, 3);
  say("other", h);
  w(1, 1, (long)"sys\n", 4);
  return (int)(h & 0x3f);
}
