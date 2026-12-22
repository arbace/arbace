/* A call's shape against its callee's (queue 832's review, doc/core/BACKEND-PILOT.md §21): a C program built without musl
   (CI_NO_MUSL=1 bin/ci nodes) into native-shape.nodes, raised into native-shape.core (arbace.kernel.cstruct/flat-text, unit
   name native-shape); its output through write(2). Twelve address-taken functions of one prototype beside the aggregate
   returning ones called through pointers (the candidates of a call through a pointer: only callees its shape fits, M2);
   void functions called through a pointer typed to return a wide value (UB in C, ci's 0: M1), one of them right after a
   wide call so its result registers hold a count in range (the silent half); aggregates of 3, 5 and 13 bytes as variadic
   arguments between scalars (their size rounded to 8); functions reading ci's own list of their further arguments
   (__builtin_va_arg_pack and its length) called from a natively called frame; a variadic caller whose aggregate result's
   temporary ends where its own variadic arguments begin (the hidden result's address exact). bin/core-kernel native-sample
   runs it on the evaluator, against native-shape.out (its output and status), and natively, against the evaluator's run. */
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
static unsigned long mem(const void *p, unsigned long n) {
  const unsigned char *c = p; unsigned long h = 1469598103934665603UL;
  for (unsigned long i = 0; i < n; i++) h = (h ^ c[i]) * 1099511628211UL;
  return h;
}

/* M2: twelve long(long) functions taken first; mk3's and twist's calls through pointers must not lose their slots to them */
static long f0(long a) { return a + 1; }
static long f1(long a) { return a * 3; }
static long f2(long a) { return a - 7; }
static long f3(long a) { return a ^ 0x55; }
static long f4(long a) { return a << 2; }
static long f5(long a) { return a >> 1; }
static long f6(long a) { return a * a; }
static long f7(long a) { return ~a; }
static long f8(long a) { return a + 1000; }
static long f9(long a) { return a * 17 + 3; }
static long f10(long a) { return a % 13; }
static long f11(long a) { return -a; }
static long (*tab[12])(long) = { f0, f1, f2, f3, f4, f5, f6, f7, f8, f9, f10, f11 };
static long apply(long (*f)(long), long x) { return f(x); }
struct S3 { long a, b, c; };
static struct S3 mk3(long x) { struct S3 s = { x, x * 2, x * 3 }; return s; }
static struct S3 twist(struct S3 s, long k) { struct S3 r = { s.c + k, s.a - k, s.b ^ k }; return r; }

/* M1: void callees through a pointer typed __int128(long) */
static __int128 wmk(long k) { return ((__int128)(k + 0x1234) << 64) | (unsigned long)(k * 7 + 1); }
static __int128 sinkw;
static void vw(long a) { sinkw = wmk(a + 3); }
static void vvoid(long a) { (void)a; }
static __int128 asw(__int128 (*g)(long), long a) { return g(a); }

/* aggregates of odd sizes as variadic arguments */
struct O3 { char c[3]; };
struct O5 { char c[5]; };
struct O13 { char c[13]; };
static unsigned long odd(int n, ...) {
  __builtin_va_list ap; __builtin_va_start(ap, n); unsigned long h = 0;
  for (int i = 0; i < n; i++) {
    struct O3 a = __builtin_va_arg(ap, struct O3); long x = __builtin_va_arg(ap, long);
    struct O5 b = __builtin_va_arg(ap, struct O5); double d = __builtin_va_arg(ap, double);
    struct O13 c = __builtin_va_arg(ap, struct O13); int y = __builtin_va_arg(ap, int);
    h = h * 31 + mem(&a, 3) + x + mem(&b, 5) + dbits(d) + mem(&c, 13) + y;
  }
  __builtin_va_end(ap);
  return h;
}

/* readers of ci's own list of their further arguments */
static unsigned long sum(int n, ...) {
  __builtin_va_list ap; __builtin_va_start(ap, n); unsigned long h = 0;
  for (int i = 0; i < n; i++) h = h * 31 + __builtin_va_arg(ap, long);
  __builtin_va_end(ap);
  return h;
}
static unsigned long fwd(int n, ...) { return sum(n, __builtin_va_arg_pack()) + __builtin_va_arg_pack_len(); }
static unsigned long fwd2(int n, ...) { unsigned long r = 0; if (n > 1) { { r = sum(n, __builtin_va_arg_pack()); } } return r * 2; }
static unsigned long fwd3(int n, ...) { unsigned long r = 0; for (int i = 0; i < 2; i++) { if (i) r += __builtin_va_arg_pack_len() * 5; } return r + n; }

/* a variadic caller: its aggregate result's temporary the last of its frame, its variadic arguments right after */
struct S2 { long a, b; };
static struct S2 mk2(long x) { struct S2 s = { x + 1, x * 5 }; return s; }
static unsigned long vcall(long n, ...) {
  __builtin_va_list ap; __builtin_va_start(ap, n);
  long pad[1] = { n * 3 };
  struct S2 r = mk2(n);
  unsigned long h = r.a + r.b + pad[0];
  for (long i = 0; i < n; i++) h = h * 31 + __builtin_va_arg(ap, long);
  __builtin_va_end(ap);
  return h;
}

int main(void) {
  unsigned long h = 0;
  for (int i = 0; i < 48; i++) h = h * 31 + apply(tab[i % 12], i * 7 + 1);
  say("twelve", h);
  struct S3 (*m)(long) = mk3;
  struct S3 (*t)(struct S3, long) = twist;
  h = 0;
  for (int i = 0; i < 6; i++) { struct S3 s = t(m(i), i + 1); h = h * 31 + s.a * 7 + s.b * 3 + s.c; }
  say("sret", h);
  h = 0;
  for (int k = 0; k < 6; k++) {
    __int128 a = asw(wmk, k);
    __int128 b = asw((__int128 (*)(long))vw, k);
    h = h * 31 + (unsigned long)a + (unsigned long)(a >> 64) * 3 + (unsigned long)b * 5 + (unsigned long)(b >> 64) * 7;
  }
  say("stale", h);
  h = 0;
  for (int k = 0; k < 4; k++) { __int128 v = asw((__int128 (*)(long))vvoid, k); h = h * 31 + (unsigned long)v + (unsigned long)(v >> 64); }
  say("wvoid", h);
  struct O3 a = { { 1, 2, 3 } }; struct O5 b = { { 4, 5, 6, 7, 8 } };
  struct O13 c = { { 9, 8, 7, 6, 5, 4, 3, 2, 1, 0, 1, 2, 3 } };
  h = 0;
  for (int k = 0; k < 4; k++) { a.c[0] = k; h = h * 31 + odd(2, a, (long)k, b, 1.5 * k, c, k + 1, b, -1L, a, 0.25, c, -k); }
  say("odd", h);
  h = 0;
  for (long k = 0; k < 5; k++) h = h * 31 + fwd(3, k, k + 1, k + 2) + fwd2(2, k, 7L) + fwd3(1, k, k, k);
  say("pack", h);
  h = 0;
  for (long k = 0; k < 5; k++) h = h * 31 + vcall(3, k, k + 1, k + 2);
  say("vcall", h);
  return (int)(h & 0x3f);
}
