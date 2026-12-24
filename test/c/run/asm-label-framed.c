/* ci-run verdict: exit 0. A function an asm label names mach$signal is a C program's handler as any other: three raises run it three
   times, and the signal is not blocked after them. ci took the name for a machine program's, whose handler only notes the signal
   (mach-signals-1223's report): once, blocked after. Checks itself. */
#include <signal.h>
#include <stdio.h>
static int n;
void h(int) __asm__("mach$signal");
void h(int s) { (void)s; n++; }
int main(void) {
  struct sigaction sa = {0};
  sigset_t m;
  sa.sa_handler = h;
  sigaction(SIGUSR1, &sa, 0);
  raise(SIGUSR1); raise(SIGUSR1); raise(SIGUSR1);
  sigprocmask(SIG_BLOCK, 0, &m);
  int blocked = sigismember(&m, SIGUSR1);
  printf("ran %d of 3, blocked after %d\n", n, blocked);
  return n == 3 && !blocked ? 0 : 1;
}
