/* arm64's far float slots (mlir-native-1222, doc/core/SPEC.md §35.11; the review's far.c made small by the preprocessor): A64's ldr
   and str of a d register reach 32760 bytes, slot 4095; past it fmem reaches a slot through x16 (x17, the frame's float slots,
   kept). big has some 4400 double locals and their temporaries (past slot 8191 too, where the offset takes movz and movk): far
   ones read late and out of order, a direct call's float result, a variadic call's and a memory parameter's float arguments,
   and a loop whose four values are far slots, written in it, a call inside (with the allocator, several far slots loaded and
   stored together: x17 kept between them); tern, a double conditional's yields of far slots (class f's copy). Built without
   musl (CI_NO_MUSL=1 bin/ci nodes) into native-far.nodes, raised into native-far.core (arbace.kernel.cstruct/flat-text, unit
   name native-far); native-far.out is the evaluator's. bin/core-kernel native-sample --only far emits it for amd64 and arm64
   in each register mode with no function refused, and runs the host's natively against the evaluator. */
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
static double dret(double a, double b) { return a * 0.5 + b; }
static double vsum(int n, ...) {
  __builtin_va_list ap; __builtin_va_start(ap, n);
  double s = 0;
  for (int i = 0; i < n; i++) s = s * 1.25 + __builtin_va_arg(ap, double);
  __builtin_va_end(ap);
  return s;
}
static double padr(double a) { double *p = &a; *p = *p * 3.0; return a; }
/* L1: a local of its own value; L4400(v): the 4400 locals v0000 .. v4399 */
#define L1(n) double n = (s = s * 0.999 + 1.0);
#define L10(p) L1(p##0) L1(p##1) L1(p##2) L1(p##3) L1(p##4) L1(p##5) L1(p##6) L1(p##7) L1(p##8) L1(p##9)
#define L100(p) L10(p##0) L10(p##1) L10(p##2) L10(p##3) L10(p##4) L10(p##5) L10(p##6) L10(p##7) L10(p##8) L10(p##9)
#define L1000(p) L100(p##0) L100(p##1) L100(p##2) L100(p##3) L100(p##4) L100(p##5) L100(p##6) L100(p##7) L100(p##8) L100(p##9)
#define L4400(p) L1000(p##0) L1000(p##1) L1000(p##2) L1000(p##3) L100(p##40) L100(p##41) L100(p##42) L100(p##43)
static double big(double seed) {
  double s = seed;
  L4400(v)
  double r = v4399 * 0.5 + v0001 + v4096 * 0.25 + v4095 + v2048;
  r = r * 0.5 + v4300 + v4097 * 0.125 + v0007 + v4211;
  double a = v4390, b = v4391, c = v4392, d = v4393;
  for (int i = 0; i < 5; i++) { a = a * 0.5 + b; b = b * 0.75 + c; c = dret(c, d); d = d + a; }
  double c1 = dret(v4399, v4096);
  double c2 = vsum(4, v4095, v4096, v4097, v4398);
  double c3 = padr(v4100);
  say("loop", dbits(a + b + c + d));
  say("c1", dbits(c1)); say("c2", dbits(c2)); say("c3", dbits(c3));
  return r + a + b + c + d + c1 + c2 + c3;
}
static double tern(double seed, int sel) {
  double s = seed;
  L4400(w)
  double t = sel ? w4097 : w4095;
  double u = sel > 1 ? w4399 : t + w4096;
  return t + u + w4397;
}
int main(void) {
  say("big", dbits(big(1.0)));
  say("tern1", dbits(tern(2.0, 1)));
  say("tern0", dbits(tern(2.0, 0)));
  say("tern2", dbits(tern(2.0, 2)));
  return 0;
}
