/* The core's passes' sample (doc/core/SPEC.md §34): a C program built without musl (CI_NO_MUSL=1 bin/ci nodes) into
   pass-sample.nodes, raised into pass-sample.core, run on the evaluator before and after arbace.kernel.passes. Each function
   holds the case one rule is for; each of the rules broken (passes/mutants) changes a line, the status or the fault. With an
   argument d a division by zero whose value nothing uses, e one of constants once its slot is known, l a load from an unmapped address whose value nothing uses. */
long __syscall3(long, long, long, long);
static int g[8];
static int calls;

static void say(const char *tag, unsigned long v) {
  char b[40];
  int k = 0;
  while (*tag) b[k++] = *tag++;
  b[k++] = ' ';
  for (int i = 60; i >= 0; i -= 4) b[k++] = "0123456789abcdef"[(v >> i) & 15];
  b[k++] = '\n';
  __syscall3(1, 1, (long)b, k);
}

/* leaves, inlined: a value of a straight line, one of early returns, floats rounded at the call, no value, a loop; not
   inlined: one that may trap, one that calls */
static unsigned mix(unsigned h, unsigned v) { h ^= v << 7; h += v >> 3; h *= 2654435761u; return h ^ (h >> 16); }
static int clamp(int x, int lo, int hi) { if (x < lo) return lo; if (x > hi) return hi; return x; }
static float scale(float x, double y) { return x * y; }
static void nothing(int x) { x += 1; }
static int tri(int n) { int s = 0; for (int i = 1; i <= n; i++) { if (i == 5) continue; s += i; } return s; }
static int later(int c) { int x; if (c) x = 3; else x = 0; return x + c; }
static int quot(int a, int b) { return a / b; }
static int bump(int x) { calls++; return x; }

/* folds: wraps at each width once the constants are in place */
static unsigned long folds(void) {
  int big = 2147483647, one = 1; unsigned char c = 250; unsigned u = 0; short s = 32767; long l = 1;
  unsigned long r = (unsigned)(big + one);
  c += 10; u -= 1; s += one; l <<= 40;
  r = r * 31 + c; r = r * 31 + u; r = r * 31 + (unsigned short)s; r = r * 31 + (unsigned long)l;
  double d = 0.1; float f = d * 3; d = f * 7.0;
  if (one) r += 5; else r += bump(1);
  if (!one) r += bump(2);
  while (0) r += bump(3);
  return r + (unsigned long)(d * 1e6) + (one && c ? 9 : bump(4)) + (u || bump(5));
}

/* copies and constants of slots through the structured regions */
static int regions(int n) {
  int a = 1, b = n, s = 0, k = 5;
  int old = b; b = b + 100; s += old;            /* old is not b's new value */
  for (int i = 0; i < n; i++) { s += a; a = a + i; if (i == 2) k = 7; }
  s = s * 10 + a; s = s * 10 + k;
  if (n > 3) { a = 4; k = 1; } else { a = 4; k = 2; }
  s = s * 10 + a + k;
  int m = 1;
  if (n == 6) goto in;
  m = 2;
in:
  s = s * 10 + m;
  switch (n) { case 1: m = 8; break; case 6: m += 3; default: s += m; }
  return s + m;
}

/* a loop and a switch entered past their heads by goto *, the labels' addresses in a static's table (another command of the
   unit); once by a plain goto: a is 7 there, 3 at the head */
static int entered(int n) {
  static void *tab[] = { &&in, &&body, &&out };
  int a = 7, s = 0, i = 0;
  if (n == 1) goto *tab[0];
  if (n == 2) goto *tab[1];
  a = 3;
  for (; i < 2; i++) { s += a; in: s += 10; }
  switch (n) { case 0: s += 100; break; body: s += 1000; break; default: s += 10000; }
  s = s * 10 + a;
out:
  return s;
}
static int passed(int n) {
  int a = 7, s = 0, i = 0;
  if (n) goto in;
  a = 3;
  for (; i < 2; i++) { s += a; in: s += 10; }
  return s * 10 + a;
}

/* the memory: a load kept before a store of its place, a store kept */
static int memory(int i) {
  int before = g[i]; g[i] = before * 2 + 1; int after = g[i];
  g[(i + 1) & 7] = after;
  int x = g[i]; bump(x); g[i] = 0;
  int was = g[i + 1]; g[i + 1] = 6; g[7] += was;  /* was, read once, after the store */
  return before * 1000 + after * 10 + x + g[(i + 1) & 7] + g[7] * 3;
}

int main(int argc, char **argv) {
  int zero = argc - argc;
  if (argc > 1 && argv[1][0] == 'd') { quot(7, zero); (void)(8 / zero); return 3; }
  if (argc > 1 && argv[1][0] == 'e') { int none = 0; (void)(8 / none); return 3; }
  if (argc > 1 && argv[1][0] == 'l') { (void)*(volatile int *)(long)(0x7f00000000L + zero); return 3; }
  unsigned h = 1;
  for (int i = 0; i < 50; i++) h = mix(mix(h, i), mix(i, h));
  say("mix", h);
  say("clamp", (unsigned long)(clamp(-4, 0, 9) + 10 * clamp(40, 0, 9) + 100 * clamp(argc + 4, 0, 9)));
  float f = 0; for (int i = 0; i < 9; i++) f = scale(f + i, 1.1);
  say("scale", (unsigned long)(f * 65536.0f));
  nothing(4); int t = 0; for (int i = 0; i < 4; i++) t = t * 10 + tri(i + 3) + later(i & 1);
  say("tri", (unsigned long)t);
  say("folds", folds()); say("regions", (unsigned long)(regions(6) * 1000L + regions(2)));
  say("entered", (unsigned long)(entered(0) * 1000000L + entered(1)) * 10000 + entered(2) + passed(0) * 7 + passed(1));
  g[3] = 11; int m = memory(3); say("memory", (unsigned long)(m * 100L + memory(3)));
  say("calls", (unsigned long)calls);
  return (int)((h ^ (unsigned)t) & 0x3f);
}
