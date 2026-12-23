/* ci-run verdict: exit 0. alarm's answer as musl gives it from setitimer's old value: the seconds left, rounded up (tv_sec plus 1
   for any microseconds; Linux's own alarm rounds at a half second), so 1.5 s left gives 2, 1.3 s 2 and 0.2 s 1, never 0 while
   armed; alarm(0) disarms. No row checked alarm's answer below its whole seconds (the reading of crt-signals-1223's smaller
   notes: alarm-round.c, musl's "2 2 1"). Checks itself. */
#include <stdio.h>
#include <signal.h>
#include <time.h>
#include <unistd.h>
static int bad;
static void want(const char *what, long long got, long long exp) {
  if (got != exp) { printf("BAD %s: %lld, want %lld\n", what, got, exp); bad = 1; } else printf("%s: %lld\n", what, got);
}
static void nap(long ms) { struct timespec t = {ms / 1000, (ms % 1000) * 1000000L}; nanosleep(&t, 0); }
int main(void) {
  signal(SIGALRM, SIG_IGN);
  alarm(2); nap(500);
  want("1.5 s left", alarm(2), 2);
  nap(700);
  want("1.3 s left", alarm(1), 2);
  nap(800);
  want("0.2 s left", alarm(0), 1);
  want("disarmed", alarm(0), 0);
  return bad;
}
