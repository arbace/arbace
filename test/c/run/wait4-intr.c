/* ci-run verdict: exit 0. waitpid for a child that runs 1 s, an interval timer's SIGALRM at 200 ms: a handler without
   SA_RESTART makes it -1 EINTR at about 200 ms (wait4 answers -ERESTARTSYS), the child waited for after; one with SA_RESTART
   waits on to the child's end, the handler run. crt's wait4 held the thread in the host's wait to the child's end (the reading
   of crt-signals-1223, F3: wait4-alarm.c, gcc's "waitpid EINTR, handler 1, after about 1 s"). Checks itself. */
#define _GNU_SOURCE
#include <stdio.h>
#include <errno.h>
#include <signal.h>
#include <spawn.h>
#include <sys/time.h>
#include <sys/wait.h>
#include <time.h>
#include <unistd.h>
extern char **environ;
static int bad;
static void want(const char *what, long long got, long long exp) {
  if (got != exp) { printf("BAD %s: %lld, want %lld\n", what, got, exp); bad = 1; } else printf("%s: %lld\n", what, got);
}
static volatile int ran;
static void h(int s) { (void)s; ran++; }
static long ms(struct timespec *a) {
  struct timespec b;
  clock_gettime(CLOCK_MONOTONIC, &b);
  return (b.tv_sec - a->tv_sec) * 1000 + (b.tv_nsec - a->tv_nsec) / 1000000;
}
static int round_(int flags) {
  struct sigaction sa = {0};
  struct itimerval t = {{0, 0}, {0, 200000}};
  struct timespec a;
  char *argv[] = {"sleep", "1", 0};
  pid_t pid;
  int st = -1, r, e;
  long took;
  sa.sa_handler = h;
  sa.sa_flags = flags;
  sigaction(SIGALRM, &sa, 0);
  ran = 0;
  if (posix_spawn(&pid, "/bin/sleep", 0, 0, argv, environ)) { puts("no spawn"); return 2; }
  clock_gettime(CLOCK_MONOTONIC, &a);
  setitimer(ITIMER_REAL, &t, 0);
  r = waitpid(pid, &st, 0);
  e = errno;
  took = ms(&a);
  if (flags) {
    want("SA_RESTART: waitpid gives the child", r == pid, 1);
    want("  its status 0", st, 0);
    want("  the handler ran", ran, 1);
    want("  after the child's end", took >= 800, 1);
  } else {
    want("no SA_RESTART: waitpid -1", r, -1);
    want("  EINTR", e, EINTR);
    want("  the handler ran", ran, 1);
    want("  before the child's end", took < 800, 1);
    want("  the child waited for after", waitpid(pid, &st, 0) == pid, 1);
    want("  its status 0", st, 0);
  }
  return 0;
}
int main(void) {
  if (round_(0) || round_(SA_RESTART)) return 2;
  return bad;
}
