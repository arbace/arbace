/* Native calls (native-calls-1223, doc/core/SPEC.md §59): a C program built without musl (CI_NO_MUSL=1 bin/ci nodes) into
   native-calls.nodes, raised into native-calls.core (arbace.kernel.cstruct/flat-text, unit name native-calls); its output
   through write(2). bin/core-kernel native-sample runs it natively against the evaluator and native-calls.out, its steps held
   to its probe row, and its controls (emit --smem-fcvt, --plan-swap) each rejected by the judge.
   - fbits: a float parameter in memory (its address taken), called natively with NaNs, quiet and signaling, of both signs:
     ci's storeArg rounds the double to a float by crt's F64ToF32, which keeps a NaN's sign and the payload's top 23 bits, a
     signaling one signaling when those 23 bits are not all zero, else quiet 0x400000 (before native-calls-1223 each such call was its step);
   - twice, thrice: calls through a table of pointers, each target's first call its step (its first entry, which Go checks);
   - other: a function called through a pointer of another type (a double one as a long one), which no candidate takes: the
     call's step, as the evaluator runs it;
   - say: two integer parameters, which emit --plan-swap's plan gives each other's register. */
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

static unsigned fbits(float f) {
  unsigned char *s = (unsigned char *)&f;
  return (unsigned)s[0] | (unsigned)s[1] << 8 | (unsigned)s[2] << 16 | (unsigned)s[3] << 24;
}
static float ofbits(unsigned u) { union { unsigned u; float f; } x; x.u = u; return x.f; }

static long twice(long a) { return 2 * a + 1; }
static long thrice(long a) { return 3 * a - 1; }
static long (*const tab[2])(long) = { twice, thrice };
static double dsq(double x) { return x * x; }

int main(void) {
  static const unsigned nans[4] = { 0x7fc00000u, 0xffc00001u, 0x7f800001u, 0xff812345u };
  float q[4];
  for (int i = 0; i < 4; i++) q[i] = ofbits(nans[i]);
  unsigned long h = 0;
  for (int r = 0; r < 5; r++)
    for (int i = 0; i < 4; i++) h = h * 31 + fbits(q[i]);
  say("fbits", h);
  say("fbits1", fbits(q[2]));
  h = 0;
  for (int i = 0; i < 12; i++) h = h * 31 + tab[i & 1](i);
  say("table", h);
  long (*o)(long) = (long (*)(long))dsq;
  say("other", (unsigned long)o(3));
  return (int)(h & 0x3f);
}
