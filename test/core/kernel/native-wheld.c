/* Go's wide values (nwide, CR12-P37 (b), doc/core/BACKEND-PILOT.md §20) in natively called frames of stride 3, across nested
   native calls, at reused addresses: review 819's probe p4.c, committed. A C program built without musl (CI_NO_MUSL=1
   bin/ci nodes) into native-wheld.nodes, raised into native-wheld.core (arbace.kernel.cstruct/flat-text, unit name
   native-wheld); its output through write(2). argv[1] N: 100 N + 40 rounds (none: 40; native-wheld.out, the evaluator's
   output, its status 57). ldr returns a call's result directly: no native entry (CR12-P38 (a)). bin/core-kernel
   native-sample runs it natively against the evaluator, and with flatrun --native-nwide off (the control of P37). */
long __syscall3(long, long, long, long);
static void say(const char *tag, unsigned long v) {
  char b[48]; int k = 0;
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
static _BitInt(256) r256(int i) { return ((_BitInt(256))(i + 5) << 190) - i; }
static _BitInt(256) q256(int i) { return ((_BitInt(256))(i * 3 + 1) << 140) + 77 * i; }
static unsigned long g(_BitInt(256) v, unsigned long s, _BitInt(256) u) { return (unsigned long)v ^ (unsigned long)(v >> 190) * 3 ^ s * 31 ^ (unsigned long)(u >> 140); }
/* r256's result Go's (stride 3: no 256-bit operation in the frame) while hold2(d - 1) runs natively above it */
static unsigned long hold2(int d, long double x) {
  if (d <= 0) return bits(x);
  return g(r256(d), hold2(d - 1, x * 1.25L), q256(d));
}
/* the same shape, other values, the same addresses */
static unsigned long sib2(int d, long double x) {
  if (d <= 0) return bits(x) + 1;
  return g(q256(d + 9), sib2(d - 1, x - 0.5L), r256(d * 2));
}
static long double ldr(long double x, int d) { return d ? ldr(x * 0.5L + 1, d - 1) : x; }
int main(int argc, char **argv) {
  int n = 0;
  if (argc > 1) for (const char *p = argv[1]; *p; p++) n = n * 10 + (*p - '0');
  unsigned long h = 0;
  for (int i = 0; i < n * 100 + 40; i++) {
    h = h * 31 + hold2(i % 13, i);
    h = h * 31 + sib2((i * 7) % 11, i);
    h = h * 31 + bits(ldr(i, i % 5));
  }
  say("nwide", h);
  say("deep", hold2(1500, 0.5L) ^ sib2(1400, 1.5L));
  return (int)(h & 0x3f);
}
