/* A call through a pointer with more than eight candidates (queue 862, CR12-P42 (e), doc/core/BACKEND-PILOT.md §22): twelve
   functions of one prototype and two it takes with no native entry between them (goto *e), so that a pointer is the first's, the last's,
   any between them's or no candidate's. A C program built without musl (CI_NO_MUSL=1 bin/ci nodes) into native-many.nodes,
   raised into native-many.core (arbace.kernel.cstruct/flat-text, unit name native-many); its output through write(2).
   bin/core-kernel native-sample runs it natively against the evaluator and native-many.out. */
long __syscall3(long, long, long, long);
static void say(const char *tag, unsigned long v) {
  char b[48]; int k = 0;
  while (*tag) b[k++] = *tag++;
  b[k++] = ' ';
  for (int i = 60; i >= 0; i -= 4) b[k++] = "0123456789abcdef"[(v >> i) & 15];
  b[k++] = '\n';
  __syscall3(1, 1, (long)b, k);
}
typedef long fn(long, long);
static long f0(long a, long b) { return a + b; }
static long f1(long a, long b) { return a - b * 3; }
static long f2(long a, long b) { long t[9]; for (int i = 0; i < 9; i++) t[i] = a * i; return t[b & 7] + 2; }
static long f3(long a, long b) { return (a ^ b) * 5; }
/* no native entry: goto *e */
static long g0(long a, long b) { void *l[2] = { &&x, &&y }; goto *l[b & 1]; x: return a * 11; y: return b * 13; }
static long f4(long a, long b) { double d = a; return (long)(d / 3) + b; }
static long f5(long a, long b) { return b ? f5(b, 0) * 2 + a : a + 5; }
static long f6(long a, long b) { return a * b + 6; }
static long g1(long a, long b) { void *l[2] = { &&x, &&y }; goto *l[a & 1]; x: return a * 17; y: return b * 19; }
static long f7(long a, long b) { return (a >> 3) + b * 7; }
static long f8(long a, long b) { char c[300]; for (int i = 0; i < 300; i++) c[i] = a + i; return c[b & 255] * 8; }
static long f9(long a, long b) { return a % (b * b + 1) + 9; }
static long f10(long a, long b) { return ~a + b * 10; }
static long f11(long a, long b) { return (a << 2) - b + 11; }
static fn *const all[] = { f0, f1, f2, f3, g0, f4, f5, f6, g1, f7, f8, f9, f10, f11 };
static long apply(fn *f, long a, long b) { return f(a, b); }
int main(int argc, char **argv) {
  unsigned long h = 0;
  for (long i = 0; i < 700; i++) h = h * 31 + apply(all[i % 14], i * 37, i >> 2);
  say("many", h);
  for (int i = 0; i < 14; i++) h = h * 31 + apply(all[13 - i], h & 0xffff, i);
  say("down", h);
  return (int)(h & 0x3f);
}
