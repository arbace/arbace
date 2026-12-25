/* The depth of calls (cr12-depth-1222, doc/core/BACKEND-PILOT.md §33): main and a recursion that makes the depth of calls the
   first argument (main the first frame, the recursion's last call, of 0, the deepest), of the second argument's kind: d direct, m
   mutual, p through a function pointer; w makes as many shallow calls (rd(1), 2 frames) as the first argument says, which a
   native return that did not give its count back would fault on; t recurses as d after a thread started and ended (native
   calls off from then on, CR12-P12 (a): every call the step's, on Go's stack), s with setjmp in each frame (the review of
   cr12-depth-1222: both ended in Go's fatal error before flatrun raised Go's stack limit, debug.SetMaxStack). The core's programs have ci's "stack overflow" fault (139) past MaxDepth, 1<<18 frames
   (coreflat.MaxDepth): 262,143 runs, 262,145 faults, on the evaluator and natively, where each native call counts. Before, a
   native call did not: 262,145 ran natively, and past about 296,000 frames Go's stack of a gigabyte ran out (a fatal error, 2).
   A C program built without musl (CI_NO_MUSL=1 bin/ci nodes) into native-depth.nodes, raised into native-depth.core
   (arbace.kernel.cstruct/flat-text, unit name native-depth); its result through write(2), its status the result's low six
   bits. bin/core-kernel native-sample (--only depth) runs it on the evaluator and natively in each register mode, decodes
   amd64's images, and has emit --depth-uncounted, the control, run past the bound. */
typedef unsigned long long U;
long __syscall3(long, long, long, long);
static void say(const char *tag, U v) {
  char b[40]; int k = 0;
  while (*tag) b[k++] = *tag++;
  b[k++] = ' ';
  for (int i = 60; i >= 0; i -= 4) b[k++] = "0123456789abcdef"[(v >> i) & 15];
  b[k++] = '\n';
  __syscall3(1, 1, (long)b, k);
}
static U rd(U n) { return n == 0 ? 7 : rd(n - 1) * 3 + n; }
static U rb(U n);
static U ra(U n) { return n == 0 ? 5 : rb(n - 1) + n; }
static U rb(U n) { return n == 0 ? 9 : ra(n - 1) * 5 ^ n; }
static U (*volatile fp)(U);
typedef long sjbuf[8];
int setjmp(sjbuf);
static sjbuf sj;
static U rs(U n) { if (setjmp(sj)) return 9; return n == 0 ? 2 : rs(n - 1) + 1; }
/* a thread by musl's __clone as ci has it (CLONE_VM, _FS, _FILES, _SIGHAND, _THREAD), on a stack of its own; main waits for its flag, calling */
int __clone(int (*)(void *), void *, int, void *, ...);
static char tstack[1 << 16] __attribute__((aligned(16)));
static volatile int tdone;
static int tbody(void *a) { tdone = 1 + (int)(rd(100) & 1); return 0; }
static U rp(U n) { return n == 0 ? 11 : fp(n - 1) * 7 + n; }
int main(int argc, char **argv) {
  U d = 0; const char *p = argc > 1 ? argv[1] : "12";
  while (*p >= '0' && *p <= '9') d = d * 10 + (U)(*p++ - '0');
  char k = argc > 2 ? argv[2][0] : 'd';
  U n = d < 2 ? 0 : d - 2, r = 0;
  fp = rp;
  if (k == 'd') r = rd(n);
  if (k == 'm') r = ra(n);
  if (k == 'p') r = rp(n);
  if (k == 't') {
    __clone(tbody, tstack + sizeof tstack, 0x10f00, 0);
    while (!tdone) r += rd(1);
    r = rd(n) + tdone;
  }
  if (k == 's') r = rs(n);
  if (k == 'w') for (U i = 0; i < d; i++) r = r * 31 + rd(1);
  say("r", r);
  return (int)(r & 0x3f);
}
