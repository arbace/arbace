/* Loads in a unit with no read-only data of eight bytes or more (the review of queue 862, F2, doc/core/BACKEND-PILOT.md §22.2
   (a)): its read-only window is empty, so that every address is past it. argv[1] a, b, c or d and a digit K: the load of 1, 2
   or 4 bytes, or of a structure of 3, at the address K (0: a null pointer), ci's fault, status 139. A C program built without
   musl (CI_NO_MUSL=1 bin/ci nodes) into native-null.nodes, raised into native-null.core (arbace.kernel.cstruct/flat-text,
   unit name native-null), without a string literal or a const static (either makes the window); its output through
   write(2). bin/core-kernel native-sample runs it natively against the evaluator and native-null.out. */
long __syscall3(long, long, long, long);
static void say(char tag, unsigned long v) {
  char b[48]; int k = 0;
  b[k++] = tag;
  b[k++] = ' ';
  for (int i = 60; i >= 0; i -= 4) { int d = (v >> i) & 15; b[k++] = d < 10 ? '0' + d : 'a' + d - 10; }
  b[k++] = '\n';
  __syscall3(1, 1, (long)b, k);
}
struct q3 { signed char c[3]; };
static long one(const signed char *p) { return *p; }
static long two(const short *p) { return *p; }
static long four(const int *p) { return *p; }
static long three(const struct q3 *p) { struct q3 x = *p; return x.c[0] + x.c[2] * 3; }
static int w[4] = { 0x01020384, -5, 77, 0x7fee1234 };
int main(int argc, char **argv) {
  unsigned long h = 0;
  for (int i = 0; i < 12; i++) {
    const char *p = (const char *)w + i;
    h = h * 31 + one((const signed char *)p); h = h * 31 + two((const short *)p);
    h = h * 31 + four((const int *)p); h = h * 31 + three((const struct q3 *)p);
  }
  say('w', h);
  if (argc > 1) {
    const void *p = (const void *)(long)(argv[1][1] - '0');
    long r = 0;
    switch (argv[1][0]) { case 'a': r = one(p); break; case 'b': r = two(p); break; case 'c': r = four(p); break; case 'd': r = three(p); }
    say('r', r);
  }
  return (int)(h & 0x3f);
}
