/* Wide results of calls (queue 862, CR12-P42 (b), doc/core/BACKEND-PILOT.md §22): a function returning another's wide result
   (its type its callee's, through recursion, mutual recursion and ?:), results of more than two limbs (a _BitInt(256)'s, a
   signed _BitInt(200)'s), and wide variadic arguments that are calls' results or have more than two limbs; (the review of
   queue 862, F3) results of calls through pointers returned or thrown away by callers of narrower registers. A C program
   built without musl (CI_NO_MUSL=1 bin/ci nodes) into native-wret.nodes, raised into native-wret.core
   (arbace.kernel.cstruct/flat-text, unit name native-wret); its output through write(2). bin/core-kernel native-sample runs
   it natively against the evaluator and native-wret.out. */
long __syscall3(long, long, long, long);
static void say(const char *tag, unsigned long v) {
  char b[48]; int k = 0;
  while (*tag) b[k++] = *tag++;
  b[k++] = ' ';
  for (int i = 60; i >= 0; i -= 4) b[k++] = "0123456789abcdef"[(v >> i) & 15];
  b[k++] = '\n';
  __syscall3(1, 1, (long)b, k);
}
typedef _BitInt(256) b256;
typedef _BitInt(200) b200;
typedef unsigned __int128 u128;
static unsigned long bits(long double v) {
  union { long double l; unsigned long m[2]; } u;
  u.m[1] = 0; u.l = v;
  return u.m[0] ^ ((u.m[1] & 0xffff) * 0x9e3779b97f4a7c15ul);
}
static unsigned long mix(b256 v) {
  return (unsigned long)v ^ (unsigned long)(v >> 64) * 3 ^ (unsigned long)(v >> 128) * 5 ^ (unsigned long)(v >> 192) * 7;
}
/* a call's result returned: recursion, mutual recursion, a wrapper of a wrapper, either arm of ?: */
static long double ldr(long double x, int d) { return d ? ldr(x * 0.5L + 1, d - 1) : x; }
static u128 odd(u128 x, int d);
static u128 even(u128 x, int d) { return d ? odd(x * 3 + 1, d - 1) : x; }
static u128 odd(u128 x, int d) { return d ? even(x ^ ((u128)d << 70), d - 1) : x + 1; }
static b256 p256(long i) { return ((b256)(i + 5) << 190) - i * 77; }
static b256 w256(long i) { return p256(i * 3); }
static b256 x256(long i) { return i & 1 ? w256(i) : p256(-i); }
static b256 deep256(long i, int d) { return d ? deep256(i + d, d - 1) : w256(i); }
static b200 n200(long i) { return (b200)((b256)-i << 130) - i; }
static b200 m200(long i) { return n200(i + 1); }
/* held across other calls: the results' registers the caller's own */
static unsigned long hold(int d, long i) {
  if (!d) return mix(x256(i));
  b256 a = w256(i); b200 b = m200(i);
  unsigned long h = hold(d - 1, i + d);
  return mix(a) * 31 ^ mix(b) ^ h * 7;
}
/* wide variadic arguments: calls' results, and of three and four limbs */
static unsigned long wv(int n, ...) {
  __builtin_va_list ap; __builtin_va_start(ap, n);
  unsigned long h = n;
  for (int i = 0; i < n; i++) {
    h = h * 31 + mix(__builtin_va_arg(ap, b256));
    h = h * 31 + mix(__builtin_va_arg(ap, b200));
    h = h * 31 + __builtin_va_arg(ap, int);
    u128 u = __builtin_va_arg(ap, u128);
    h = h * 31 + (unsigned long)(u ^ u >> 64);
    h = h * 31 + bits(__builtin_va_arg(ap, long double));
  }
  __builtin_va_end(ap);
  return h;
}
/* through a pointer (the review of queue 862, F3): a wide result returned (a call with no known type), and one thrown away by a
   caller whose own wide registers are narrower than its callee's */
typedef b256 f256(long);
typedef _BitInt(1024) b1024;
typedef b1024 f1024(long);
static f256 *const fs[] = { p256, w256, x256 };
static b1024 q1024(long i) { return ((b1024)-i << 900) + i; }
static f1024 *const gs[] = { q1024 };
static b256 retptr(f256 *f, long i) { return f(i); }
static b256 retptr2(f256 *f, long i) { return i & 1 ? retptr(f, i) : p256(i); }
static unsigned long mix1024(b1024 v) { return mix((b256)v) + mix((b256)(v >> 256)) * 3 + mix((b256)(v >> 512)) * 5 + mix((b256)(v >> 768)) * 7; }
static unsigned long drop(long i) { u128 k = even(i, 3); q1024(i); w256(i); gs[0](i); fs[i % 3](i); return (unsigned long)(k ^ k >> 64); }
int main(int argc, char **argv) {
  unsigned long r = 0, v = 0, w = 0;
  for (int i = 0; i < 40; i++) {
    r = r * 31 + bits(ldr(i, i % 5));
    u128 u = even(i, i % 7); r = r * 31 + (unsigned long)(u ^ u >> 64);
    w = w * 31 + mix(x256(i)); w = w * 31 + mix(deep256(i, i % 4)); w = w * 31 + mix(m200(i));
    w = w * 31 + hold(i % 6, i);
    v = v * 31 + wv(2, w256(i), n200(i), i, even(i, 3), ldr(i, 2), p256(i) + 1, m200(i) - 3, -i, (u128)i << 80, (long double)i / 4);
  }
  say("ret", r); say("wide", w); say("va", v);
  unsigned long p = 0;
  for (int i = 0; i < 40; i++) {
    p = p * 31 + mix(fs[i % 3](i)); p = p * 31 + mix(retptr(fs[i % 3], i)); p = p * 31 + mix(retptr2(fs[i % 3], i));
    p = p * 31 + mix1024(gs[0](i)); p = p * 31 + drop(i);
  }
  say("ptr", p);
  return (int)((r ^ w ^ v ^ p) & 0x3f);
}
