/* ci-run verdict: exit 0. CLOCK_TAI is the wall clock's kind (some seconds past it at most), as is CLOCK_REALTIME_ALARM where the
   machine has it (else EINVAL, both calls); 10 is no clock; the clocks that have no sleep say EOPNOTSUPP before the time asked is
   looked at, and the others sleep. Linux 7.3.9's answers. Before c-silent-2-1223 8, 10 and 11 gave ci the time since its
   start. Checks itself. */
#include <errno.h>
#include <stdio.h>
#include <sys/syscall.h>
#include <time.h>
#include <unistd.h>

static int bad;
static void want(const char *w, int id, long got, long exp) {
  if (got != exp) printf("clock %d, %s: %ld, not %ld\n", id, w, got, exp), bad = 1;
}
static int get(int id, struct timespec *t) { return syscall(SYS_clock_gettime, id, t) ? errno : 0; }
static int res(int id) { struct timespec t; return syscall(SYS_clock_getres, id, &t) ? errno : 0; }
static int nap(int id, int fl, struct timespec *t) { return syscall(SYS_clock_nanosleep, id, fl, t, 0) ? errno : 0; }

int main(void) {
  struct timespec real, t, u, ms = {0, 2000000}, wrong = {0, -1};
  get(0, &real);
  want("gettime", 11, get(11, &t), 0);
  want("seconds past the wall clock's in 0..60", 11, t.tv_sec - real.tv_sec >= 0 && t.tv_sec - real.tv_sec <= 60, 1);
  int e = get(8, &t);
  if (e) want("gettime", 8, e, EINVAL);
  else want("seconds past the wall clock's in 0..2", 8, t.tv_sec - real.tv_sec >= 0 && t.tv_sec - real.tv_sec <= 2, 1);
  want("getres as gettime", 8, res(8), e);
  want("getres as gettime", 9, res(9), get(9, &t));
  want("getres", 11, res(11), 0);
  want("gettime", 10, get(10, &t), EINVAL);
  want("getres", 10, res(10), EINVAL);
  want("gettime", 12, get(12, &t), EINVAL);
  static const int none[] = {3, 4, 5, 6};
  for (int i = 0; i < 4; i++) {
    want("sleep", none[i], nap(none[i], 0, &ms), EOPNOTSUPP);
    want("sleep, a wrong time", none[i], nap(none[i], 0, &wrong), EOPNOTSUPP);
  }
  want("sleep", 10, nap(10, 0, &wrong), EINVAL);
  want("sleep, a wrong time", 1, nap(1, 0, &wrong), EINVAL);
  static const int some[] = {0, 1, 7, 11};
  for (int i = 0; i < 4; i++) {
    int id = some[i];
    get(id, &t);
    if ((t.tv_nsec += 5000000) >= 1000000000) t.tv_nsec -= 1000000000, t.tv_sec++;
    want("sleep until", id, nap(id, TIMER_ABSTIME, &t), 0);
    get(id, &u);
    want("the time reached", id, u.tv_sec > t.tv_sec || (u.tv_sec == t.tv_sec && u.tv_nsec >= t.tv_nsec), 1);
  }
  return bad;
}
