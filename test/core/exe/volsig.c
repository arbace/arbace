/* c-volatile-1222 (doc/core/SPEC.md §12.11): volatile objects another writes, in a static executable. A SIGALRM handler writes
   what a loop with no call in it waits for: a member, an element, through a pointer; a volatile local counted in a loop the
   handler leaves by siglongjmp keeps its last value; a read whose value is unused still faults, under a SIGSEGV handler. The status
   is 42, as gcc 15.2.0's at -O0 and -O2. native-exe-sample builds it as raised, with the registers' loops, and after the core's
   passes; with the mutant volatile-merge (the passes before the mark) the first wait never ends. */
#include <setjmp.h>
#include <signal.h>
#include <sys/time.h>
static struct { int pad; volatile int flag; } st;
static volatile int arr[4];
static volatile long turns;
static sigjmp_buf env;
static void set(int s) { st.flag = 1; arr[2] = 5; }
static void leave(int s) { siglongjmp(env, 1); }
static void arm(void (*f)(int)) { struct itimerval t = { { 0, 0 }, { 0, 20000 } }; signal(SIGALRM, f); setitimer(ITIMER_REAL, &t, 0); }
static int member(void) { int n = st.flag; while (!st.flag) ; return n + st.flag; }
static int pointer(volatile int *p) { int n = p[2]; while (p[2] == n) ; return p[2]; }
static int element(int i) { int n = arr[i & 3]; while (arr[i & 3] == n) turns++; return arr[i & 3]; }
static int local(void) {
  volatile long n = 0; volatile int k = 1;
  if (sigsetjmp(env, 1) == 0) { k = 2; arm(leave); for (;;) { n++; k = 3; } }
  return (n > 0) + k;
}
static int unused(volatile int *volatile p) { signal(SIGSEGV, leave); if (sigsetjmp(env, 1) == 0) { *p; return 0; } return 1; }
int main(void) {
  int s;
  arm(set); s = member();                         /* 1 */
  arr[2] = 0; arm(set); s += pointer(arr);        /* 6 */
  arr[2] = 0; arm(set); s += element(2);          /* 11 */
  s += local();                                   /* 15 */
  s += unused(0) + unused(&arr[1]);               /* 16 */
  return s + (turns > 0) + 25;                    /* 42 */
}
