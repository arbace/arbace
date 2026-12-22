/* c-volatile-1222 (doc/core/SPEC.md §12.10): __builtin_add_overflow into a volatile object a SIGALRM handler writes too. The object is
   written once and never read back: 1 + 2 never overflows, whatever the handler left there. The status is 42, as gcc 15.2.0's at -O0
   and -O2; the answer read back from the object is 1 or 2 (native-exe-sample's control volov-read-back). */
#include <signal.h>
#include <sys/time.h>
static volatile int g, n;
static void on(int s) { g = 12345; n++; }
int main(void) {
  struct itimerval t = { { 0, 100 }, { 0, 100 } }; int bad = 0;
  signal(SIGALRM, on); setitimer(ITIMER_REAL, &t, 0);
  while (n < 20000) bad += __builtin_add_overflow(1, 2, &g);
  return bad ? 1 + (bad > 100) : 42;
}
