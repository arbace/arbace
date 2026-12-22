/* Memory outside the four windows' first slabs (CR12-P53, doc/core/BACKEND-PILOT.md §25): the program's own mappings, which
   musl's malloc takes its groups from, and a second thread's stack. A window goes to a mapping once a step has touched it; it must
   go when the mapping does. argv[1] picks the case.

   none: `fill`, a hash over two mappings written and read (the steps: the first touches); `fresh`, one unmapped and mapped
         again at its address: zeros, not the bytes it had; `thread`, a thread whose locals lie in its mapping, beside main;
   u:    a load from a mapping after its munmap: the evaluator's fault at the address;
   s:    a store there.

   A C program built without musl (CI_NO_MUSL=1 bin/ci nodes) into native-map.nodes, raised into native-map.core
   (arbace.kernel.cstruct/flat-text, unit name native-map); its output goes through write(2). */
long __syscall3(long, long, long, long);
long __syscall6(long, long, long, long, long, long, long);
int __clone(int (*)(void *), void *, int, void *, ...);
static void say(const char *tag, long v) {
  char b[48]; int k = 0;
  while (*tag) b[k++] = *tag++;
  b[k++] = ' ';
  for (int i = 60; i >= 0; i -= 4) b[k++] = "0123456789abcdef"[((unsigned long)v >> i) & 15];
  b[k++] = '\n';
  __syscall3(1, 1, (long)b, k);
}
enum { N = 4096 };
static long *map(long *at) { return (long *)__syscall6(9, (long)at, N * sizeof(long), 3, 0x22, -1, 0); }
static void unmap(long *p) { __syscall3(11, (long)p, N * sizeof(long), 0); }
static long fill(long *p, long *q) {
  long h = 7;
  for (int i = 0; i < N; i++) { p[i] = i * 31 + 5; q[N - 1 - i] = i ^ 1234; }
  for (int i = 0; i < N; i++) h = h * 33 + (p[i] ^ q[i]);
  return h;
}
static volatile int done;
static long got;
static int body(void *a) {
  long t[64], h = (long)a;
  for (int r = 0; r < 20; r++) {
    for (int i = 0; i < 64; i++) t[i] = i * h + r;
    for (int i = 0; i < 64; i++) h = h * 17 + t[63 - i];
  }
  got = h; done = 1;
  return 0;
}
int main(int argc, char **argv) {
  char c = argc > 1 ? argv[1][0] : 0;
  long *p = map(0), *q = map(0);
  say("fill", fill(p, q));
  unmap(q);
  if (c == 'u') say("u", q[5]);
  if (c == 's') { q[5] = 1; say("s", 1); }
  long *r = map(q), z = r == q;
  for (int i = 0; i < N; i++) z += r[i];
  say("fresh", z);
  long *k = map(0);
  __clone(body, k + N, 0x10f00, (void *)3L);
  while (!done) __syscall3(24, 0, 0, 0);
  say("thread", got);
  return 43;
}
