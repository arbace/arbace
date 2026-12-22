/* First entries (CR12-P44 (c), doc/core/BACKEND-PILOT.md §25): a function's direct callees are checked, and their native
   entries filled, at its own first entry. A function first entered by a native call comes to Go for its own callees once (its
   armed entry), its frame made and nothing of it run, so what that visit must keep is what each shape here prints.

   chain: five deep, each called once, by one caller only;
   args:  integer, float, aggregate and varargs arguments of a function whose first entry is armed, and its locals;
   even:  a mutual recursion met first by a native call, 400 deep;
   self:  a recursion that is its own only callee;
   dead:  a callee in a branch never taken: checked, never entered;
   sj:    a longjmp out of an armed first entry's callee into the setjmp prompt of a function entered from Go;
   ptr:   a function reached through a pointer alone: its first call is the step CR12-P44 (c) leaves;
   alias: a function called by an alias alone (CR12-P52), its long double result's type known through it; with the argument d
          it divides by zero, and the fault's trace names the alias, as ci's;
   gone:  a callee the emitter refuses in one image (emit --refuse gone) and whose word is changed in another: the step.

   A C program built without musl (CI_NO_MUSL=1 bin/ci nodes) into native-entry.nodes, raised into native-entry.core
   (arbace.kernel.cstruct/flat-text, unit name native-entry); its output goes through write(2). */
long __syscall3(long, long, long, long);
static void say(const char *tag, long v) {
  char b[48]; int k = 0;
  while (*tag) b[k++] = *tag++;
  b[k++] = ' ';
  for (int i = 60; i >= 0; i -= 4) b[k++] = "0123456789abcdef"[((unsigned long)v >> i) & 15];
  b[k++] = '\n';
  __syscall3(1, 1, (long)b, k);
}
struct S { long a, b, c; };
static long c5(long x) { return x * 7 + 1; }
static long c4(long x) { long y = c5(x + 1); return y ^ x; }
static long c3(long x) { long y = c4(x + 2); return y - x; }
static long c2(long x) { long y = c3(x + 3); return y * 3 + x; }
static long c1(long x) { long y = c2(x + 4); return y + x; }
static long leaf(long a, double d) { return a * 10 + (long)(d * 4); }
static long args(long a, double d, struct S s, float f, int n, ...) {
  long z[4] = {1, 2, 3}, t = 0;
  __builtin_va_list ap;
  __builtin_va_start(ap, n);
  for (int i = 0; i < n; i++) t = t * 5 + __builtin_va_arg(ap, long);
  __builtin_va_end(ap);
  return leaf(a, d) + s.a * 100 + s.b * 1000 + s.c * 10000 + (long)(f * 8) + t * 1000000 + z[0] + z[1] + z[2] + z[3];
}
static int odd(int n);
static int even(int n) { return n == 0 ? 1 : odd(n - 1); }
static int odd(int n) { return n == 0 ? 0 : even(n - 1); }
static long self(long n) { return n < 2 ? n : self(n - 1) + self(n - 2); }
static long never(long x) { return c5(x) / x; }
static long dead(long x) { return x > 1000 ? never(x) : x + 5; }
static long jb[64];
static void deeper(long v) { __builtin_longjmp(jb, 1); }
static void deep(long v) { if (v > 2) deeper(v); }
static long sj(long v) { volatile long w = v; if (__builtin_setjmp(jb)) return w + 40; deep(v); return w; }
static long viaptr(long x) { return leaf(x, 0.5) ^ 85; }
static long (*volatile fp)(long) = viaptr;
static long gone(long x) { return x * 9 + 2; }
static long hasgone(long x) { return gone(x) + gone(x + 1); }
static long under(long x, long y) { return leaf(x, 1.5) / y; }
static long over(long x, long y) __attribute__((alias("under")));
static long double wunder(long x) { return x * 3.0L; }
static long double wover(long x) __attribute__((alias("wunder")));
static long double wvia(long x) { return wover(x); }
int main(int argc, char **argv) {
  struct S s = {1, 2, 3};
  say("chain", c1(5));
  say("args", args(3, 2.75, s, 1.5f, 3, 4L, 5L, 6L));
  say("even", even(400) * 2 + even(401));
  say("self", self(15));
  say("dead", dead(7));
  say("sj", sj(3));
  say("ptr", fp(11) + fp(12));
  say("alias", over(9, 4 - (argc > 1 ? 4 : 0)) + (long)wvia(5));
  say("gone", hasgone(6));
  return 41;
}
