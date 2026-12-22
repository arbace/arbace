/* Long double calls in natively called frames (queue 819, CR12-P36 (b), doc/core/BACKEND-PILOT.md §20), queue 819's probe
   committed after review 819: a C program built without musl (CI_NO_MUSL=1 bin/ci nodes) into native-wcalls.nodes, raised
   into native-wcalls.core (arbace.kernel.cstruct/flat-text, unit name native-wcalls); its output through write(2). lfact: a
   long double result, recursive; ldeep: 1,500 frames deep; mix: double, long double, float and int parameters; outer,
   middle and inner: a chain of natively called frames, the innermost's steps (division by zero, inf, NaN) nested; pnorm and
   pval: a struct holding long doubles by pointer and by value; apply: calls through function pointers; vsum: a variadic
   function; h128 and via256: __int128 with long double, and a _BitInt(256) call result Go holds. bin/core-kernel
   native-sample runs it on the evaluator, against native-wcalls.out (its output, status 33), and natively, against the
   evaluator's run. */
long __syscall3(long, long, long, long);
static void say(const char *tag, unsigned long v) {
  char b[48];
  int k = 0;
  while (*tag) b[k++] = *tag++;
  b[k++] = ' ';
  for (int i = 60; i >= 0; i -= 4) b[k++] = "0123456789abcdef"[(v >> i) & 15];
  b[k++] = '\n';
  __syscall3(1, 1, (long)b, k);
}
static unsigned long bits(long double v) {
  union { long double l; unsigned long m[2]; } u;
  u.m[1] = 0; u.l = v;
  return u.m[0] ^ ((u.m[1] & 0xffff) * 0x9e3779b97f4a7c15ul);
}
/* results returned, recursion */
static long double lfact(int n) { return n <= 1 ? 1.0L : n * lfact(n - 1); }
/* a long double parameter, recursion and deep frames */
static long ldeep(long double x, int n) {
  if (n == 0) return (long)bits(x);
  return ldeep(x * 1.0001L + 0.5L, n - 1) ^ n;
}
/* mixed with doubles, floats and integers, a long double result */
static long double mix(double a, long double b, float c, int d, long double e) {
  return a * b + c - d * e;
}
/* a chain of natively called frames, each a long double parameter; the innermost steps (a division by zero, an infinity, a NaN:
   xdiv's and the compares' slow paths) in a natively called frame */
static long double inner(long double v, long double w) {
  long double q = v / w;
  return (q != q) ? -1.0L : (q > 1e4000L ? 2.0L : q);
}
static long double middle(long double v, int k) { return inner(v, k - 3) + inner(-v, (long double)k) * 0.5L; }
static long double outer(long double v, int k) { return middle(v + k, k) - middle(v, k + 1); }
/* structs holding long doubles: by pointer and by value */
struct P { long double x; int k; long double y; };
static long double pnorm(const struct P *p) { return p->x * p->x + p->y * p->k; }
static long double pval(struct P p) { return p.x - p.y * p.k; }
/* function pointers */
static long double twice(long double v) { return v + v; }
static long double third(long double v) { return v / 3; }
static long double apply(long double (*f)(long double), long double v, int n) {
  for (int i = 0; i < n; i++) v = f(v);
  return v;
}
/* varargs: va_arg of long double */
static long double vsum(int n, ...) {
  __builtin_va_list ap; __builtin_va_start(ap, n);
  long double s = 0;
  for (int i = 0; i < n; i++) s += __builtin_va_arg(ap, long double);
  __builtin_va_end(ap);
  return s;
}
/* other wide parameters: __int128 (two limbs) and _BitInt(256) (four) */
static unsigned long h128(unsigned __int128 v, long double s) { return (unsigned long)v ^ (unsigned long)(v >> 64) * 31u ^ bits(s); }
static unsigned long h256(_BitInt(256) v) { return (unsigned long)v ^ (unsigned long)(v >> 192); }
/* a wide call result too wide for its natively called frame's area (its stride 3): Go holds it across the frame's exits */
static _BitInt(256) mk256(int i) { return ((_BitInt(256))(i + 3) << 150) - i; }
static unsigned long via256(int i) { return h256(mk256(i)) ^ (unsigned long)i; }
static long double accum;
static void addto(long double v) { accum = accum * 0.75L + v; }
int main(void) {
  unsigned long h = 0;
  for (int i = 0; i < 26; i++) h = h * 31 + bits(lfact(i));
  say("lfact", h);
  say("lfact20", bits(lfact(20)));
  say("ldeep", (unsigned long)ldeep(1.25L, 1500));
  h = 0;
  for (int i = 0; i < 40; i++) h = h * 31 + bits(mix(i * 0.5, 1.0L / (i + 1), (float)i / 7, i - 20, 3.0L - i));
  say("mix", h);
  h = 0;
  for (int k = 0; k < 8; k++) h = h * 31 + bits(outer(1.5L * k, k));
  say("outer", h);
  say("outer0", bits(outer(0.0L, 0)));
  struct P p = { 1.25L, 3, -0.5L };
  h = 0;
  for (int i = 0; i < 10; i++) { p.x = p.x * 1.5L; p.k = i; h = h * 31 + bits(pnorm(&p)) + bits(pval(p)); }
  say("struct", h);
  say("fptr", bits(apply(twice, 1.0L, 40)) ^ bits(apply(third, 7.0L, 30)));
  say("vsum", bits(vsum(4, 1.0L, 2.5L, -0.25L, 1e300L * 1e300L)));
  h = 0;
  for (int i = 0; i < 20; i++) {
    unsigned __int128 v = ((unsigned __int128)(i + 1) << 70) * 0x123456789abcdefull + i;
    h = h * 31 + h128(v, i * 0.1L);
    h = h * 31 + h256(((_BitInt(256))v << 100) - i);
    h = h * 31 + via256(i);
  }
  say("wide", h);
  for (int i = 0; i < 30; i++) addto(i * 0.3L);
  say("accum", bits(accum));
  return (int)(h & 0x3f);
}
