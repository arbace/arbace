/* The windows after a poll's yield (doc/core/BACKEND-PILOT.md §25.3; native-yield-1223): a native loop with no call gives way at its
   poll, and another thread, or a timer's handler, changes the memory the loop reads or writes. The loop must see the change.
   argv[1]: who, then what.

   who:   t  a thread, main in a loop without a call;
          h  a SIGALRM handler over the same loop;
          c  a function called through a pointer in each turn (no poll needed: the call's step);
   what:  b  brk grown past the heap's capacity, which moves its bytes, then the flag set: the loop ends;
          m  the flag's page unmapped and mapped again at its place, the flag set: the loop ends;
          r  the page made read-only: the loop's next store faults;
          u  the page unmapped: the loop's next load faults;
          l  the function in the loop has locals in memory, the handler (or the thread) its own: the first's must stay.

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
  if (what == 'l') { volatile long v[64]; mine(v, 7000); if (v[63] == 7063) *(volatile long *)p = 1; }
  if (what == 'b') { __syscall1(12, brk0 + (4 << 20)); *(volatile long *)p = 1; }
  if (what == 'm') { __syscall3(11, (long)p, PAGE, 0); map(p, PAGE, 0x10); *(volatile long *)p = 1; }
  if (what == 'r') __syscall3(10, (long)p, PAGE, 1);
  if (what == 'u') __syscall3(11, (long)p, PAGE, 0);
  done = 1;
}
static int body(void *a) { while (!ready) __syscall3(24, 0, 0, 0); change(); return 0; }
static void handler(int s) { change(); }
/* a handler with a frame and no call: what it overwrites, were the stack's pointer the wrong one, is the locals below the loop's */
static void over(int s) { volatile long v[256]; for (int i = 0; i < 256; i++) v[i] = 7000 + i; if (v[255] == 7255) *(volatile long *)p = 1; }
static void nothing(void) { }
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
  if (what == 'b') { brk0 = __syscall1(12, 0); __syscall1(12, brk0 + PAGE); p = (long *)brk0; } else p = map(0, PAGE, 0);
  p[0] = 0; p[1] = 0;
  if (who == 't') { long *k = map(0, STACK, 0); __clone(body, (char *)k + STACK, 0x10f00, 0); }
  if (who == 'h') {
    struct { void (*h)(int); unsigned long flags; void (*r)(void); unsigned long mask; } sa = { what == 'l' ? over : handler, 0, 0, 0 };
    long tv[4] = { 0, 0, 0, 20000 };
    __syscall4(13, 14, (long)&sa, 0, 8);
    __syscall3(38, 0, (long)tv, 0);
  }
  if (who == 'c') say(by_call() ? "flag 1\n" : "flag 0\n");
  else if (what == 'r') { store_on(); say("store 1\n"); }
  else if (what == 'u') { load_on(); say("load 1\n"); }
  else if (what == 'l') say(keep_locals() ? "locals 1\n" : "locals 0\n");
  else say(wait_flag() ? "flag 1\n" : "flag 0\n");
  return 43;
}
