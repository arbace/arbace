/* Item 390 (cr12-wl-1221, doc/core/BACKEND-PILOT.md §23.8): the wide registers' native area of a frame Go entered must not
   live on Go's stack, which a step may move. argv[1] picks the case; each prints its long double's significand three times.

   a: f entered from Go (main's call is its first entry, a step). Its callee's first entry is a step inside it, and that step
      checks the callee and grows the goroutine's stack. Then f loads a long double into its one wide register and returns
      it. Its area of 3 words was on the stack: the code wrote the value at the old address (the context's word 26) and Go
      read the moved area, so the first call returned 0.

   The controls pass either way:
   b: the same shape with three wide registers (a larger area: always the heap's);
   c: a native of ci in the callee's place, with one wide register (its step checks nothing, so the stack does not grow);
   d: the value loaded before the step and kept across it (three wide registers: the heap's).

   e: (item 453, review rv12's L1) f entered from Go loops with no step, only its back edges' yields, then loads the long
      double into its one wide register and returns it: the stack moved at a yield's Gosched, never after a step, so
      flatrun --native-stack-move must move it at the yields too to catch the area made as before.

   A C program built without musl (CI_NO_MUSL=1 bin/ci nodes) into native-wlstack.nodes, raised into native-wlstack.core
   (arbace.kernel.cstruct/flat-text, unit name native-wlstack); its output goes through write(2). bin/core-kernel
   native-sample runs each case natively against the evaluator, and cases a and e with flatrun --native-wlheap off (the area
   made as before) and --native-stack-move on as their controls. */
long __syscall3(long, long, long, long);
int feclearexcept(int);
static void say(const char *tag, unsigned long v) {
  char b[48]; int k = 0;
  while (*tag) b[k++] = *tag++;
  b[k++] = ' ';
  for (int i = 60; i >= 0; i -= 4) b[k++] = "0123456789abcdef"[(v >> i) & 15];
  b[k++] = '\n';
  __syscall3(1, 1, (long)b, k);
}
union L { long double l; unsigned long m[2]; };
static unsigned long ga(void) { return 5; }
static unsigned long gb(void) { return 6; }
static unsigned long gd(void) { return 7; }
static long double fa(void) { union L u; ga(); u.m[0] = 0x8000000000000009ul; u.m[1] = 0x3fff; return u.l; }
static long double fb(void) {
  union L u; gb(); u.m[0] = 0x800000000000000bul; u.m[1] = 0x3fff; long double a = u.l;
  u.m[0] = 0x800000000000000dul; long double b = u.l; return a < b ? a : b;
}
static long double fc(void) { union L u; feclearexcept(0); u.m[0] = 0x800000000000000ful; u.m[1] = 0x3fff; return u.l; }
static long double fd(void) { union L u; u.m[0] = 0x8000000000000011ul; u.m[1] = 0x3fff; long double x = u.l; gd(); return x; }
static long double fe(long n) {
  union L u; unsigned long s = 0;
  for (long i = 0; i < n; i++) s += i ^ (s >> 3);
  u.m[0] = 0x8000000000000013ul | (s & 0); u.m[1] = 0x3fff; return u.l;
}
int main(int argc, char **argv) {
  char c = argc > 1 ? argv[1][0] : 'a';
  for (int i = 0; i < 3; i++) {
    union L u;
    u.l = c == 'b' ? fb() : c == 'c' ? fc() : c == 'd' ? fd() : c == 'e' ? fe(100000) : fa();
    say(c == 'b' ? "b" : c == 'c' ? "c" : c == 'd' ? "d" : c == 'e' ? "e" : "a", u.m[0]);
  }
  return 0;
}
