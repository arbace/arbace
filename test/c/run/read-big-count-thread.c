/* ci-run verdict: exit 0. read-big-count.c with a second thread alive (waiting in read(2) on another pipe): 300 reads of a 64
   MiB count on a pipe holding one byte, the process's peak memory grown by under 256 MiB. The c-left-rows round 3 re-check's MEDIUM
   (rvclr3-bigthread.c): with threads crt's read still made a buffer of the count asked. Checks itself (gcc's run on x86-64 to
   confirm). */
#include <stdio.h>
#include <pthread.h>
#include <unistd.h>
#include <sys/resource.h>
static int bad;
static void want(const char *what, long long got, long long exp) {
  if (got != exp) { printf("BAD %s: %lld, want %lld\n", what, got, exp); bad = 1; } else printf("%s: %lld\n", what, got);
}
static char buf[64 << 20]; static int w[2]; static volatile int started;
static void *waiter(void *x) { (void)x; char c; started = 1; return (void *)(long)read(w[0], &c, 1); }
int main(void) {
  int fd[2]; struct rusage r0; getrusage(RUSAGE_SELF, &r0);
  want("pipe", pipe(fd), 0);
  pipe(w);
  pthread_t t; pthread_create(&t, 0, waiter, 0);
  while (!started) sched_yield();
  long tot = 0;
  for (int i = 0; i < 300; i++) { write(fd[1], "x", 1); tot += read(fd[0], buf, sizeof buf); }
  want("bytes read, one a read", tot, 300);
  want("the byte read", buf[0], 'x');
  struct rusage ru;
  want("getrusage", getrusage(RUSAGE_SELF, &ru), 0);
  want("peak memory under 256 MiB", ru.ru_maxrss - r0.ru_maxrss < 256 * 1024, 1); /* over what the runner had at the start */
  write(w[1], "y", 1);
  void *r; pthread_join(t, &r);
  want("the waiter's read", (long)r, 1);
  return bad;
}
