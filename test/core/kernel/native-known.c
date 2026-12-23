/* native-known-window-1223 (doc/core/BACKEND-PILOT.md §5.1): the accesses whose place is known inside this activation's frame
   or a plain static, each tested in its own window alone (arbace.kernel.native/known-accesses, the ISAs' access-window!). Known:
   frame's, own's, merged's and put's locals (the stack's window), main's out, bounds's s3[2] (its last 8 bytes: 16 + 8 = 24,
   its size), protect's pg[16] and pg[4104] (the data's), ro's k4[2] (the read-only data's, a load). Not known: put's p[1] (a
   parameter: another activation's frame), merged's q[1] (a variable set from the frame on one path and from s3 on the other),
   bounds's 8 bytes at s3 + 20 and outside's s3[-1], s3[3] and the offset that wraps (outside s3's 24 bytes; outside is never
   run), ro's t2[1] (thread-local), ro_store's store into k4 (read-only: its step traps, SIGSEGV), and say's b[k] (a variable
   index). protect (argument m) stores into pg, mprotects its first page PROT_READ, stores into its second, then into the
   first: SIGSEGV, as Linux, natively too (the window crt narrows: coreflat's memWindows.set after the call's step). h (the
   review's w2) maps a page and stores into it, so that cover gives it the data's window and the data's slab, at hs[1]'s step,
   the heap's: hs[2] and hs[3] are known stores that miss the first window and land through the second, read
   back by the chain. u (the review's w4) unmaps pg's second page and maps a fresh one there (MAP_FIXED): a known load
   reads its 0, never the old byte 2. Built
   without musl (CI_NO_MUSL=1 bin/ci nodes) into native-known.nodes, raised into native-known.core (arbace.kernel.cstruct/
   flat-text, unit name native-known); native-known.known the accesses emitted known (emit --known-out, either ISA's), and
   native-known-ARG.out the evaluator's output for each argument. bin/core-kernel native-sample --only known judges it. */
long __syscall3(long, long, long, long);
long __syscall6(long, long, long, long, long, long, long);
static void say(const char *tag, long v) {
  char b[48];
  int k = 0;
  while (*tag) b[k++] = *tag++;
  b[k++] = ' ';
  for (int i = 60; i >= 0; i -= 4) b[k++] = "0123456789abcdef"[(v >> i) & 15];
  b[k++] = '\n';
  __syscall3(1, 1, (long)b, k);
}
static long s3[3];
static const long k4[4] = {11, 22, 33, 44};
static _Thread_local long t2[2];
static char pg[8192] __attribute__((aligned(4096)));
static long hs[4];
static long frame(void) {
  long a[4];
  for (int i = 0; i < 4; i++) a[i] = i * 3;
  a[3] = a[0] + a[1];
  return a[2] + a[3];
}
static void put(long *p) {
  long z[4];
  for (int i = 0; i < 4; i++) z[i] = p[0] + i;
  p[1] = 5 + z[3] - z[3];
}
static long own(void) {
  long a[2] = {1, 2};
  put(a);
  return a[1];
}
static long bounds(void) {
  s3[2] = 7;
  long v = s3[2];
  *(long *)((char *)s3 + 20) = 9;
  return v + s3[0];
}
static long merged(int which, long *out) {
  long a[2] = {3, 4};
  long *q;
  if (which) q = a; else q = s3;
  q[1] = 8;
  *out = q[1];
  return a[1];
}
static long ro(void) { return k4[2] + t2[1]; }
static void ro_store(void) { *(long *)&k4[1] = 9; }
static void protect(void) {
  pg[16] = 1;
  pg[4096 + 8] = 2;
  say("before", pg[16] + pg[4096 + 8]);
  long r = __syscall3(10, (long)pg, 4096, 1);
  say("mprotect", r);
  pg[4096 + 8] = 3;
  say("next page", pg[4096 + 8]);
  pg[16] = 4;
  say("not reached", pg[16]);
}
static void remap(void) {
  pg[16] = 1;
  pg[4096 + 8] = 2;
  say("munmap", __syscall3(11, (long)pg + 4096, 4096, 0));
  long r = __syscall6(9, (long)pg + 4096, 4096, 3, 0x32, -1, 0);
  say("mmap fixed", r == (long)pg + 4096);
  say("fresh page", pg[4096 + 8]);
  pg[4096 + 8] = 7;
  say("stored", pg[4096 + 8]);
}
static long rd(long *volatile *pp, int i) { return (*pp)[i]; }
static void heap_window(void) {
  long *m = (long *)__syscall6(9, 0, 4096, 3, 0x22, -1, 0);
  m[0] = 1;
  hs[1] = 5;
  hs[2] = 6;
  hs[3] = hs[2] + 1;
  long *volatile p = hs;
  say("hs2 known", hs[2]);
  say("hs1 chain", rd(&p, 1));
  say("hs2 chain", rd(&p, 2));
  say("hs3 chain", rd(&p, 3));
  say("m0", m[0]);
  say("m1", m[1]);
}
long outside(int i) {
  if (i == 0) return s3[-1];
  if (i == 1) return s3[3];
  return *(long *)((char *)s3 + 0x7fffffffffffffffL);
}
int main(int argc, char **argv) {
  if (argc > 1 && argv[1][0] == 'h') { heap_window(); return 0; }
  long out = 0;
  say("frame", frame());
  say("own", own());
  t2[1] = 6;
  say("bounds", bounds());
  say("merged", merged(argc > 2, &out) + out);
  say("ro", ro());
  if (argc > 1 && argv[1][0] == 'r') ro_store();
  if (argc > 1 && argv[1][0] == 'm') protect();
  if (argc > 1 && argv[1][0] == 'u') remap();
  if (argc > 1 && argv[1][0] == 'w') say("outside", outside(argc));
  return 0;
}
