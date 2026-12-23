/* The windows after a poll's yield (doc/core/BACKEND-PILOT.md §25.3; native-yield-1223): a native loop with no call gives way at its
   poll, and another thread, or a timer's handler, changes the memory the loop reads or writes. The loop must see the change.
   argv[1]: who, then what.

   who:   t  a thread, main in a loop without a call;
          h  a SIGALRM handler over the same loop;
          c  a function called through a pointer in each turn (no poll needed: the call's step);
          s  a SIGSEGV handler, run inside the step of a store into a PROT_NONE page (it opens the page, so the store is
             done again): no call and no poll between the loops before and after;
   what:  b  brk grown past the heap's capacity, which moves its bytes, then the flag set: the loop ends;
          m  the flag's page unmapped and mapped again at its place, the flag set: the loop ends;
          r  the page made read-only: the loop's next store faults;
          u  the page unmapped: the loop's next load faults;
          l  the function in the loop has locals in memory, the handler (or the thread) its own: the first's must stay;
          c  the same (h alone), the handler's by a native call of its own: the arena's records of the chain must stay;
          t  the handler (h alone) faults: the trace names the chain it interrupted;
          d  (h alone) the loop lies under 20,000 calls, all native, and the handler makes 250,000: past the
             core's MaxDepth, a stack overflow (ci by itself, whose bound is four times that, prints its line).

   With s a third letter, x: one more slab touched before the fault, so that the windows are given in the other order.

   A C program built without musl (CI_NO_MUSL=1 bin/ci nodes) into native-yield.nodes, raised into native-yield.core
   (arbace.kernel.cstruct/flat-text, unit name native-yield); its output goes through write(2). */
long __syscall1(long, long);
long __syscall3(long, long, long, long);
long __syscall4(long, long, long, long, long);
long __syscall6(long, long, long, long, long, long, long);
int __clone(int (*)(void *), void *, int, void *, ...);
enum { PAGE = 4096, STACK = 1 << 16 };
static char what;
static long *p, brk0;
static volatile int ready, done;
static long *map(long *at, long n, int fixed) { return (long *)__syscall6(9, (long)at, n, 3, 0x22 | fixed, -1, 0); }
static __attribute__((noinline)) void mine(volatile long *v, long x) { for (int i = 0; i < 64; i++) v[i] = x + i; }
static void change(void) {
  if (done) return;
  if (what == 'l' || what == 'c') { volatile long v[64]; mine(v, 7000); if (v[63] == 7063) *(volatile long *)p = 1; }
  if (what == 'b') { __syscall1(12, brk0 + (4 << 20)); *(volatile long *)p = 1; }
  if (what == 'm') { __syscall3(11, (long)p, PAGE, 0); map(p, PAGE, 0x10); *(volatile long *)p = 1; }
  if (what == 'r') __syscall3(10, (long)p, PAGE, 1);
  if (what == 'u') __syscall3(11, (long)p, PAGE, 0);
  done = 1;
}
static int body(void *a) { while (!ready) __syscall3(24, 0, 0, 0); change(); return 0; }
static void handler(int s) { if (ready) change(); }
/* a handler with a frame and no call: what it overwrites, were the stack's pointer the wrong one, is the locals below the loop's */
static void over(int s) { volatile long v[256]; if (!ready) return; for (int i = 0; i < 256; i++) v[i] = 7000 + i; if (v[255] == 7255) *(volatile long *)p = 1; }
static __attribute__((noinline)) long down(long n) { return n ? down(n - 1) + 1 : 0; }
static void deep_handler(int s) { if (ready && !done) { long n = down(250000); done = 1; *(volatile long *)p = n == 250000; } }
static __attribute__((noinline)) void hurt(void) { *(volatile long *)16 = 1; }
static void hurts(int s) { if (ready) hurt(); }
static void nothing(void) { }
static long *q, *z;
static char turn;
static void say(const char *);
static void fault(int s) {
  if (done) { say(what == 'r' ? "store 0\n" : "load 0\n"); __syscall3(231, 43, 0, 0); }
  __syscall3(10, (long)q, PAGE, 3);
  change(); done = 1;
}
/* the same with a large frame of its own and no call but the system's */
static void fault_over(int s) { volatile long v[256]; for (int i = 0; i < 256; i++) v[i] = 7000 + i; __syscall3(10, (long)q, PAGE, 3); if (v[255] == 7255) *(volatile long *)p = 1; }
/* its own copies of the globals: after the fault nothing but p's page is read, so the window it had is the one asked */
static __attribute__((noinline)) long by_fault(void) {
  volatile long v[64]; long h = 0, bad = 0;
  volatile long *a = p, *b = q, *c = z; char w = what, x = turn;
  mine(v, 100);
  for (int i = 0; i < 1000; i++) if (w == 'r') a[1] = i; else h += a[1] + a[0];
  if (x == 'x') { c[0] = 1; h += a[0]; }
  b[0] = 5;
  if (w == 'r') { for (int i = 0; i < 1000; i++) a[1] = i; return h; }
  if (w == 'u') { for (int i = 0; i < 1000; i++) h += a[1]; return h; }
  if (w == 'l') { for (int i = 0; i < 64; i++) bad += v[i] != 100 + i; return !bad && a[0] == 1; }
  return a[0] == 1;
}
/* the turns are bounded, so that a loop which never sees the change ends by its own line */
enum { TURNS = 200000000 };
static long wait_flag(void) { long n = 0; ready = 1; while (!*(volatile long *)p && n < TURNS) n++; return n < TURNS; }
static __attribute__((noinline)) long keep_locals(void) {
  volatile long v[64]; long n = 0, bad = 0;
  mine(v, 100); ready = 1;
  while (!*(volatile long *)p && n < TURNS) n++;
  for (int i = 0; i < 64; i++) bad += v[i] != 100 + i;
  return n < TURNS && !bad;
}
static __attribute__((noinline)) long deep_wait(long n) {
  if (n) return deep_wait(n - 1) + 1;
  long k = 0; ready = 1;
  while (!*(volatile long *)p && k < TURNS) k++;
  return 0;
}
static long store_on(void) { long n = 0, k = 0; ready = 1; while (k < 200000 && n < TURNS) { ((volatile long *)p)[1] = n++; k += done; } return n; }
static long load_on(void) { long n = 0, k = 0, h = 0; ready = 1; while (k < 200000 && n < TURNS) { h += ((volatile long *)p)[1]; n++; k += done; } return h; }
static long by_call(void) {
  void (*volatile f)(void) = nothing; long n = 0, h = 0;
  for (; n < 100; n++) {
    if (n == 50) f = change;
    if (what == 'r') ((volatile long *)p)[1] = n; else h += ((volatile long *)p)[1];
    f();
    if ((what == 'b' || what == 'm') && *(volatile long *)p) return 1;
  }
  return 0;
}
static void say(const char *s) { int n = 0; while (s[n]) n++; __syscall3(1, 1, (long)s, n); }
int main(int argc, char **argv) {
  char who = argc > 1 ? argv[1][0] : 't';
  what = argc > 1 && argv[1][0] ? argv[1][1] : 'b';
  turn = argc > 1 && argv[1][0] && argv[1][1] ? argv[1][2] : 0;
  if (what == 'b') { brk0 = __syscall1(12, 0); __syscall1(12, brk0 + PAGE); p = (long *)brk0; } else p = map(0, PAGE, 0);
  p[0] = 0; p[1] = 0;
  if (who == 't') { long *k = map(0, STACK, 0); __clone(body, (char *)k + STACK, 0x10f00, 0); }
  if (who == 'h') {
    struct { void (*h)(int); unsigned long flags; void (*r)(void); unsigned long mask; } sa = { what == 'l' ? over : what == 't' ? hurts : what == 'd' ? deep_handler : handler, 0, 0, 0 };
    __syscall4(13, 14, (long)&sa, 0, 8);
    /* every 20 ms from here, the handlers idle until the loop has begun: nothing in the chain makes a step, whose own publishing would
       hide the yield's */
    long tv[4] = { 0, 20000, 0, 20000 };
    __syscall3(38, 0, (long)tv, 0);
  }
  if (who == 's') {
    struct { void (*h)(int); unsigned long flags; void (*r)(void); unsigned long mask; } sa = { what == 'l' ? fault_over : fault, 0x40000000, 0, 0 };
    z = map(0, PAGE, 0); q = map(0, PAGE, 0); __syscall3(10, (long)q, PAGE, 0);
    __syscall4(13, 11, (long)&sa, 0, 8);
    long r = by_fault();
    say(what == 'r' ? "store 1\n" : what == 'u' ? "load 1\n" : what == 'l' ? (r ? "locals 1\n" : "locals 0\n") : r ? "flag 1\n" : "flag 0\n");
    return 43;
  }
  if (who == 'c') say(by_call() ? "flag 1\n" : "flag 0\n");
  else if (what == 'r') { store_on(); say("store 1\n"); }
  else if (what == 'u') { load_on(); say("load 1\n"); }
  else if (what == 'd') { deep_wait(20000); say("depth 1\n"); }
  else if (what == 'l' || what == 'c') say(keep_locals() ? "locals 1\n" : "locals 0\n");
  else say(wait_flag() ? "flag 1\n" : "flag 0\n");
  return 43;
}
