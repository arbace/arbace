/* ci-run verdict: exit 0. A longjmp back to a setjmp called in a declaration's initializer (`int r = setjmp(b);`, the shape of
   signal-sync.c's sigsetjmp; queue 814, review 805's P1) resumes at that declaration: the declarations before it in the block
   are not run again, so their objects keep their values (C11 7.13.2.1: an automatic object's value is the one it had at the
   longjmp when it is volatile; a non-volatile one changed between setjmp and longjmp is indeterminate, so only the run's end is
   judged for it), and those after it are. Each case gives up after 100 passes (a lowering that ran the block from its start
   again looped forever on `a`). Checks itself: a difference returns 1. */
#include <setjmp.h>
#include <stdio.h>
static jmp_buf b1;
static sigjmp_buf b2;
static volatile int guard;
static void thr(jmp_buf b, int v) { longjmp(b, v); }
/* review 805's p/sj3.c `a`: two volatile objects declared before the setjmp, the count of longjmps in one of them */
static long ta(int n) {
  volatile long acc = 0; volatile int count = 0;
  int r = setjmp(b1);
  if (++guard > 100) return -1;
  acc = acc * 3 + r;
  if (count < n) { count++; thr(b1, count); }
  return acc;
}
/* signal-sync.c's sigsetjmp in a declaration, one declarator before it in the same declaration and one after it (run again) */
static int tb(void) {
  volatile int k = 0, r = sigsetjmp(b2, 1), after = r * 10;
  if (++guard > 100) return -1;
  k++;
  if (r < 3) siglongjmp(b2, r + 1);
  return k * 100 + after;
}
/* a non-volatile automatic object changed after setjmp: its value after the longjmp is indeterminate, never read; the volatile
   one keeps its count */
static int tc(void) {
  long plain = 1; volatile int n = 0;
  int r = setjmp(b1);
  if (++guard > 100) return -1;
  plain += 10; n++;
  if (r < 3) thr(b1, r + 1);
  return n;
}
int main(void) {
  guard = 0; long a = ta(5);
  guard = 0; int b = tb();
  guard = 0; int c = tc();
  printf("ta %ld tb %d tc %d\n", a, b, c);
  /* ta: acc = ((((0*3+1)*3+2)*3+3)*3+4)*3+5 = 179 after 5 longjmps; tb: k counts 4 passes, after = 3*10; tc: n counts 4 */
  return a == 179 && b == 430 && c == 4 ? 0 : 1;
}
