/* The executable's start and its calls through pointers (doc/core/BACKEND-PILOT.md §29.6): musl's time, whose functions look for
   the vDSO's; with the argument p a call through an address of no function, with t one of a function of another type.
   gcc -O0 -std=gnu23 -static and Arbace's executable print the same lines (p and t aside, undefined: the executable's own). */
#define _GNU_SOURCE
#include <stdio.h>
#include <time.h>
#include <sys/time.h>
#include <sched.h>
#include <sys/auxv.h>
static double two(double a, double b) { return a + b; }
int main(int argc, char **argv) {
  if (argc > 1) {
    setvbuf(stdout, 0, _IONBF, 0);
    puts("before");
    long (*volatile f)(long) = argv[1][0] == 'p' ? (long (*)(long))0x123456789abcl : (long (*)(long))(void *)two;
    printf("after %ld\n", f(1));
    return 0;
  }
  struct timespec a, b, m, n, r; struct timeval v; int bad = 0;
  if (clock_gettime(CLOCK_REALTIME, &a) || gettimeofday(&v, 0)) return 1;
  time_t t = time(0);
  if (clock_gettime(CLOCK_REALTIME, &b)) return 2;
  printf("real %d %d %d\n", a.tv_sec > 1700000000, v.tv_sec >= a.tv_sec && v.tv_sec <= b.tv_sec, t >= a.tv_sec && t <= b.tv_sec);
  clock_gettime(CLOCK_MONOTONIC, &m);
  for (int i = 0; i < 1000; i++) { clock_gettime(CLOCK_MONOTONIC, &n); bad += n.tv_sec < m.tv_sec || (n.tv_sec == m.tv_sec && n.tv_nsec < m.tv_nsec); m = n; }
  printf("monotonic %d\n", bad);
  int e = clock_getres(CLOCK_MONOTONIC, &r);
  printf("res %d %ld\n", e, r.tv_nsec);
  printf("cpu %d clock %d\n", sched_getcpu() >= 0, clock() >= 0);
  printf("page %lu\n", getauxval(AT_PAGESZ));
  return 9;
}
