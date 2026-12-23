/* ci-run verdict: exit 0. Spins on a flag an interval timer's handler sets, whose loops make a call not every turn or not
   through a function of the program's code: a call of its own function in a branch never taken (`if (verbose) tick()`) or in a
   conditional's operand never taken (`verbose ? tock() : x`), a builtin ci runs natively (__builtin_bswap32); and one whose
   every turn calls a function of its own: each ends at the timer's expiry, as on Linux. cf2g spared the count to any loop
   holding a call node, and the first three spun to their bound (the reading of crt-signals-1223, F2: hidden-call.c,
   native-call.c, gcc 0 "ended"). Each spin bounded (1e9 turns) so that a failure ends. Checks itself. */
#include <stdio.h>
#include <signal.h>
#include <sys/time.h>
static int bad;
static void want(const char *what, long long got, long long exp) {
  if (got != exp) { printf("BAD %s: %lld, want %lld\n", what, got, exp); bad = 1; } else printf("%s: %lld\n", what, got);
}
static volatile int flag, verbose;
static volatile unsigned x = 1;
static volatile long ticks;
static void h(int s) { (void)s; flag = 1; }
__attribute__((noinline)) static void tick(void) { ticks++; }
__attribute__((noinline)) static unsigned tock(void) { ticks++; return 1; }
static void arm(void) {
  struct itimerval t = {{0, 0}, {0, 50000}};
  flag = 0;
  setitimer(ITIMER_REAL, &t, 0);
}
int main(void) {
  long n;
  signal(SIGALRM, h);
  arm();
  for (n = 0; !flag && n < 1000000000; n++)
    if (verbose) tick();
  want("a call in a branch never taken: ended by the handler", flag, 1);
  arm();
  for (n = 0; !flag && n < 1000000000; n++)
    x = verbose ? tock() : x;
  want("a call in ?:'s operand never taken: ended by the handler", flag, 1);
  arm();
  for (n = 0; !flag && n < 1000000000; n++)
    x = __builtin_bswap32(x);
  want("a builtin's call: ended by the handler", flag, 1);
  arm();
  for (n = 0; !flag && n < 1000000000; n++)
    tick();
  want("a call every turn: ended by the handler", flag, 1);
  return bad;
}
