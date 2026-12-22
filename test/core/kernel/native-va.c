/* Variadic functions called natively (queue 832, doc/core/BACKEND-PILOT.md §21): a C program built without musl
   (CI_NO_MUSL=1 bin/ci nodes) into native-va.nodes, raised into native-va.core (arbace.kernel.cstruct/flat-text, unit name
   native-va); its output through write(2). ci's varargs (its Call): the arguments past the parameters written above the
   callee's frame, 8 bytes each (an aggregate its size rounded to 8), the va_list a pointer to the next one (SPEC §7.9's
   __builtin_va_list). Integer, pointer and double arguments, an aggregate's, many of them (more than any register set),
   va_copy, a va_list passed down to a function that reads on, variadic recursion, a variadic function calling another,
   long double and unsigned __int128 arguments (their limbs' words; va_arg of a long double its step), and
   __builtin_va_arg_pack_len (a function needing ci's own list of them: no native
   entry). bin/core-kernel native-sample runs it on the evaluator, against native-va.out (its output and status), and natively,
   against the evaluator's run. */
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
static unsigned long dbits(double d) { union { double d; unsigned long u; } x; x.d = d; return x.u; }

static long isum(int n, ...) {
  __builtin_va_list ap; __builtin_va_start(ap, n);
  long s = 0;
  for (int i = 0; i < n; i++) s = s * 3 + __builtin_va_arg(ap, long);
  __builtin_va_end(ap);
  return s;
}
static double dmix(const char *fmt, ...) {
  __builtin_va_list ap; __builtin_va_start(ap, fmt);
  double s = 0;
  for (; *fmt; fmt++) {
    if (*fmt == 'i') s = s * 1.5 + __builtin_va_arg(ap, int);
    else if (*fmt == 'l') s = s * 1.5 + __builtin_va_arg(ap, long);
    else if (*fmt == 'd') s = s * 1.5 + __builtin_va_arg(ap, double);
    else if (*fmt == 'p') s = s * 1.5 + *__builtin_va_arg(ap, int *);
  }
  __builtin_va_end(ap);
  return s;
}
struct T { long a; int b; char c; };
static long tsum(int n, ...) {
  __builtin_va_list ap; __builtin_va_start(ap, n);
  long s = 0;
  for (int i = 0; i < n; i++) { struct T t = __builtin_va_arg(ap, struct T); s = s * 7 + t.a + t.b - t.c; }
  __builtin_va_end(ap);
  return s;
}
/* a va_list passed down, va_copy */
static long vread(int n, __builtin_va_list *ap) { long s = 0; for (int i = 0; i < n; i++) s = s * 5 + __builtin_va_arg(*ap, long); return s; }
static long twice(int n, ...) {
  __builtin_va_list ap, aq; __builtin_va_start(ap, n);
  __builtin_va_copy(aq, ap);
  long a = vread(n, &ap);
  long b = vread(n, &aq);
  __builtin_va_end(aq); __builtin_va_end(ap);
  return a * 1000 + b;
}
/* variadic recursion; a variadic function calling another */
static long vrec(int depth, ...) {
  __builtin_va_list ap; __builtin_va_start(ap, depth);
  long x = __builtin_va_arg(ap, long), y = __builtin_va_arg(ap, long);
  __builtin_va_end(ap);
  if (depth == 0) return x + y;
  return vrec(depth - 1, y, x + depth) * 3 + 1;
}
static long outer(int n, ...) {
  __builtin_va_list ap; __builtin_va_start(ap, n);
  long a = __builtin_va_arg(ap, long), b = __builtin_va_arg(ap, long);
  __builtin_va_end(ap);
  return isum(4, a, b, a * b, (long)n) + isum(2, b, a);
}
/* long double arguments: va_arg of long double is its step */
static long double lsum(int n, ...) {
  __builtin_va_list ap; __builtin_va_start(ap, n);
  long double s = 0;
  for (int i = 0; i < n; i++) s += __builtin_va_arg(ap, long double);
  __builtin_va_end(ap);
  return s;
}
/* wide arguments (CR12-P41 (b)): unsigned __int128 and long double mixed with long */
static unsigned long wmix(int n, ...) {
  __builtin_va_list ap; __builtin_va_start(ap, n);
  unsigned long h = 0;
  for (int i = 0; i < n; i++) {
    unsigned __int128 q = __builtin_va_arg(ap, unsigned __int128);
    long k = __builtin_va_arg(ap, long);
    long double d = __builtin_va_arg(ap, long double);
    h = h * 31 + (unsigned long)(q >> 64) * 7 + (unsigned long)q + (unsigned long)k + (unsigned long)(long)(d * 1000);
  }
  __builtin_va_end(ap);
  return h;
}
/* __builtin_va_arg_pack_len: ci's own list of the arguments (no native entry) */
static inline __attribute__((always_inline)) int npack(int n, ...) { return n + __builtin_va_arg_pack_len(); }

int main(void) {
  unsigned long h = 0;
  for (int i = 0; i < 30; i++) h = h * 31 + isum(5, (long)i, (long)i * i, -7L, (long)i << 33, 3L) + isum(0) + isum(1, (long)i);
  say("isum", h);
  int k = 41;
  h = 0;
  for (int i = 0; i < 20; i++) h = h * 31 + dbits(dmix("ildpd", i, (long)i * 3, i * 0.125, &k, 1.0 / (i + 1)));
  say("dmix", h);
  struct T t1 = { 100, 20, 3 }, t2 = { -5, 6, 7 };
  say("tsum", (unsigned long)tsum(3, t1, t2, t1));
  say("many", (unsigned long)isum(24, 1L, 2L, 3L, 4L, 5L, 6L, 7L, 8L, 9L, 10L, 11L, 12L, 13L, 14L, 15L, 16L, 17L, 18L,
                                  19L, 20L, 21L, 22L, 23L, 24L));
  say("twice", (unsigned long)twice(4, 9L, 8L, 7L, 6L));
  say("vrec", (unsigned long)vrec(200, 1L, 2L));
  h = 0;
  for (int i = 0; i < 10; i++) h = h * 31 + outer(i, (long)i + 1, (long)i * 2);
  say("outer", h);
  union { long double l; unsigned long m[2]; } u;
  u.m[1] = 0; u.l = lsum(3, 1.0L, 2.5L, -0.125L);
  say("lsum", u.m[0] ^ (u.m[1] & 0xffff));
  h = 0;
  for (int i = 0; i < 12; i++) {
    unsigned __int128 q = ((unsigned __int128)(i + 3) << 80) | (unsigned)(i * 977);
    u.l = lsum(2, i * 0.5L, -1.25L);
    h = h * 31 + (u.m[0] ^ (u.m[1] & 0xffff)) + wmix(2, q, (long)i, i * 0.75L, q + 1, -7L, 2.5L);
  }
  say("wide", h);
  say("pack", (unsigned long)npack(1, 2, 3, 4));
  return (int)(h & 0x3f);
}
