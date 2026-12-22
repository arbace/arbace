/* Loads from the last seven bytes of the read-only data (queue 862, CR12-P42 (a), doc/core/BACKEND-PILOT.md §22): an access of
   1, 2 or 4 bytes that ends inside them is native, one that crosses the end ci's fault. A C program built without musl
   (CI_NO_MUSL=1 bin/ci nodes) into native-ro.nodes, raised into native-ro.core (arbace.kernel.cstruct/flat-text, unit name
   native-ro); its output through write(2). argv[1] K: also the 4 bytes at tail + K (K over 4092: past the end, status 139).
   tail is the unit's only read-only static (no string literal): its 16 bytes begin the slab, which ends on a page (queue 781,
   a15ff8646; item 475, main's ruling: a machine maps its read-only segment in pages), so the bytes from 16 to 4095 are the
   page's zeros and K from 13 to 4092 reads them; native-sample's row and the control ro-any take K 4093, the first that
   crosses the page's end. bin/core-kernel native-sample runs it natively against the evaluator and native-ro.out. */
long __syscall3(long, long, long, long);
static void say(char tag, unsigned long v) {
  char b[48]; int k = 0;
  b[k++] = tag;
  b[k++] = ' ';
  for (int i = 60; i >= 0; i -= 4) { int d = (v >> i) & 15; b[k++] = d < 10 ? '0' + d : 'a' + d - 10; }
  b[k++] = '\n';
  __syscall3(1, 1, (long)b, k);
}
struct p3 { char a, b, c; };
static const struct { int a[2]; short b; signed char c, d; int e; } tail = { { 0x01020304, -5 }, -300, 7, -8, 0x7fee1234 };
static long bytes(const char *p, int n) { long s = 0; for (int i = 0; i < n; i++) s = s * 31 + p[i]; return s; }
static long ubytes(const unsigned char *p, int n) { long s = 0; for (int i = 0; i < n; i++) s = s * 31 + p[i]; return s; }
static long halves(const short *p, int n) { long s = 0; for (int i = 0; i < n; i++) s = s * 31 + p[i]; return s; }
static long words(const int *p, int n) { long s = 0; for (int i = 0; i < n; i++) s = s * 31 + p[i]; return s; }
static float flt(const float *p) { return *p * 2; }
static int three(struct p3 x) { return x.a * 3 + x.b * 5 + x.c * 7; }
static long at(long k) { return *(const int *)((const char *)&tail + k); }
int main(int argc, char **argv) {
  const char *t = (const char *)&tail;
  unsigned long h = 0;
  for (int r = 0; r < 3; r++) {
    h = h * 31 + bytes(t, 16);
    h = h * 31 + ubytes((const unsigned char *)t, 16);
    h = h * 31 + halves((const short *)t, 8);
    h = h * 31 + words((const int *)t, 4);
    h = h * 31 + three(*(const struct p3 *)(t + 13));
    h += (long)(flt((const float *)(t + 12)) > 0);
    h = h * 31 + at(12);
  }
  say('t', h);
  if (argc > 1) {
    long k = 0;
    for (const char *p = argv[1]; *p; p++) k = k * 10 + (*p - '0');
    say('a', at(k));
  }
  return (int)(h & 0x3f);
}
