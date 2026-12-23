/* ci-run verdict: exit 0. clock() is the processor time the process has used (CLOCK_PROCESS_CPUTIME_ID), and
   CLOCK_THREAD_CPUTIME_ID the thread's: small at the start, still while the program sleeps, growing while it computes. crt gave
   the time since its start plus 1000 s, so a sleep counted and clock() began at 1000000000. Checks itself. */
#include <stdio.h>
#include <time.h>
static int bad;
static void want(const char *what, int got, int exp) {
  if (got != exp) { printf("BAD %s: %d, want %d\n", what, got, exp); bad = 1; } else printf("%s: %d\n", what, got);
}
static long long ns(clockid_t id) {
  struct timespec t;
  if (clock_gettime(id, &t)) return -1;
  return t.tv_sec * 1000000000LL + t.tv_nsec;
}
static volatile unsigned sink;
int main(void) {
  clock_t c0 = clock();
  long long p0 = ns(CLOCK_PROCESS_CPUTIME_ID), t0 = ns(CLOCK_THREAD_CPUTIME_ID), m0 = ns(CLOCK_MONOTONIC);
  want("clock() below 500 s at the start", c0 >= 0 && c0 < 500 * (clock_t)CLOCKS_PER_SEC, 1);
  want("the thread's below 500 s", t0 >= 0 && t0 < 500000000000LL, 1);
  struct timespec d = {1, 0};
  nanosleep(&d, 0);
  long long slept = ns(CLOCK_MONOTONIC) - m0;
  want("a sleep of 1 s passed", slept >= 1000000000LL, 1);
  want("the sleep costs the process less than half of it", ns(CLOCK_PROCESS_CPUTIME_ID) - p0 < slept / 2, 1);
  want("the thread too", ns(CLOCK_THREAD_CPUTIME_ID) - t0 < slept / 2, 1);
  long long p1 = ns(CLOCK_PROCESS_CPUTIME_ID), t1 = ns(CLOCK_THREAD_CPUTIME_ID);
  clock_t c1 = clock();
  long long m1 = ns(CLOCK_MONOTONIC);
  while (ns(CLOCK_PROCESS_CPUTIME_ID) - p1 < 50000000LL && ns(CLOCK_MONOTONIC) - m1 < 20000000000LL)
    for (int i = 0; i < 1000; i++) sink += i;
  want("computing costs it", ns(CLOCK_PROCESS_CPUTIME_ID) - p1 >= 50000000LL, 1);
  want("clock() grows", clock() > c1, 1);
  want("the thread's grows", ns(CLOCK_THREAD_CPUTIME_ID) > t1, 1);
  return bad;
}
