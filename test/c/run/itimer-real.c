/* ci-run verdict: exit 0. ITIMER_REAL as Linux keeps it: getitimer, setitimer's old value, alarm's seconds left (rounded up from
   a half second), EINVAL for a bad timeval or which; its SIGALRM ends a pause (-1 EINTR), a nanosleep (EINTR, rem what was left),
   a spin on a flag without a call (leftovers row 4's al2), and a periodic timer fires again. crt answered ENOSYS to pause,
   getitimer and setitimer, and alarm never fired (leftovers-1223 row 4, al1.c: gcc "1 -1", ci "0 -1"; al2.c never ended).
   Checks itself (gcc's run on x86-64 to confirm). */
#define _GNU_SOURCE
#include <stdio.h>
#include <errno.h>
#include <signal.h>
#include <time.h>
#include <unistd.h>
#include <sys/time.h>
static int bad;
static void want(const char *what, long long got, long long exp) {
  if (got != exp) { printf("BAD %s: %lld, want %lld\n", what, got, exp); bad = 1; } else printf("%s: %lld\n", what, got);
}
static long res(long r) { return r < 0 ? -errno : r; }
static volatile int n;
static void h(int s) { (void)s; n++; }
static int arm(long sec, long usec, long isec, long iusec) {
  struct itimerval t = {{isec, iusec}, {sec, usec}};
  return setitimer(ITIMER_REAL, &t, 0);
}
int main(void) {
  struct itimerval cur, old;
  struct sigaction sa = {0};
  sa.sa_handler = h;
  sigaction(SIGALRM, &sa, 0);
  getitimer(ITIMER_REAL, &cur);
  want("disarmed: value", cur.it_value.tv_sec * 1000000 + cur.it_value.tv_usec, 0);
  want("  interval", cur.it_interval.tv_sec * 1000000 + cur.it_interval.tv_usec, 0);
  want("setitimer 5 s", arm(5, 0, 0, 0), 0);
  getitimer(ITIMER_REAL, &cur);
  want("  left, in (4.5 s, 5 s]", cur.it_value.tv_sec * 1000000 + cur.it_value.tv_usec > 4500000 &&
       cur.it_value.tv_sec * 1000000 + cur.it_value.tv_usec <= 5000000, 1);
  want("  alarm(0): its seconds", alarm(0), 5);
  getitimer(ITIMER_REAL, &cur);
  want("  then disarmed", cur.it_value.tv_sec * 1000000 + cur.it_value.tv_usec, 0);
  want("alarm(3)", alarm(3), 0);
  {
    struct itimerval t = {{0, 0}, {0, 0}};
    want("  setitimer 0: disarms", setitimer(ITIMER_REAL, &t, &old), 0);
    want("  its old value's seconds", old.it_value.tv_sec, 2);
  }
  {
    struct itimerval t = {{0, 0}, {0, 1000000}};
    want("tv_usec 1000000: EINVAL", res(setitimer(ITIMER_REAL, &t, 0)), -EINVAL);
    t.it_value.tv_usec = 0; t.it_value.tv_sec = -1;
    want("tv_sec -1: EINVAL", res(setitimer(ITIMER_REAL, &t, 0)), -EINVAL);
    t.it_value.tv_sec = 1;
    want("which 3: EINVAL", res(setitimer(3, &t, 0)), -EINVAL);
    want("getitimer which 3: EINVAL", res(getitimer(3, &cur)), -EINVAL);
  }
  n = 0;
  arm(0, 50000, 0, 0);
  want("pause, ended by SIGALRM", res(pause()), -EINTR);
  want("  the handler ran", n, 1);
  n = 0;
  arm(0, 50000, 0, 0);
  {
    struct timespec t = {2, 0}, rem = {0, 0};
    want("nanosleep 2 s, interrupted", res(nanosleep(&t, &rem)), -EINTR);
    want("  rem over 1.5 s", rem.tv_sec * 1000000000L + rem.tv_nsec > 1500000000L, 1);
    want("  the handler ran", n, 1);
  }
  n = 0;
  arm(0, 50000, 0, 0);
  while (!n)
    ;
  want("a spin on the flag, ended", n, 1);
  n = 0;
  arm(0, 20000, 0, 20000);
  while (n < 3)
    pause();
  arm(0, 0, 0, 0);
  want("a periodic timer, three times", n, 3);
  getitimer(ITIMER_REAL, &cur);
  want("  then disarmed", cur.it_value.tv_sec * 1000000 + cur.it_value.tv_usec, 0);
  return bad;
}
