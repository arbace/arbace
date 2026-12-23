/* ci-run verdict: exit 0. Linux's two queues across two threads: a tkill goes to the thread's own queue, a kill to the
   process's (shared_pending), which complete_signal leaves there and only wakes the thread that takes it; dequeue_signal takes
   the thread's own first. Round 1: SIGUSR1 blocked in both threads, main sends tgkill to T, then kill: T's sigtimedwait takes its
   own (SI_TKILL), main's the process's (SI_USER), T's second none (EAGAIN). Round 2: T does not block SIGUSR1 and waits at a
   barrier, main (blocking it) sends tgkill to T, then kill: T's handler runs twice, one SI_TKILL and one SI_USER in either order.
   Round 3: T does not block it, main sends kill alone, then T blocks it: the signal is taken once in all, by T's handler, T's
   sigtimedwait or main's. crt filed a kill a thread takes in that thread's own queue, where it merged with a tkill pending there
   (the reading of crt-signals-1223's E cure, E1: twoq-threads.c, both lanes "T's handler runs: 1, want 2"). Checks itself. */
#define _GNU_SOURCE
#include <errno.h>
#include <pthread.h>
#include <signal.h>
#include <stdio.h>
#include <sys/syscall.h>
#include <time.h>
#include <unistd.h>
static int bad;
static void want(const char *what, long long got, long long exp) {
  if (got != exp) { printf("BAD %s: %lld, want %lld\n", what, got, exp); bad = 1; } else printf("%s: %lld\n", what, got);
}
static pthread_barrier_t b;
static volatile pid_t ttid;
static volatile int runs, codes[4];
static int r1, c1, e3, r3;
static void h(int s, siginfo_t *i, void *u) { (void)s; (void)u; if (runs < 4) codes[runs] = i->si_code; runs++; }
static void *t1(void *a) {
  (void)a; sigset_t s; siginfo_t si; struct timespec z = {0, 0};
  sigemptyset(&s); sigaddset(&s, SIGUSR1);
  ttid = syscall(SYS_gettid);
  pthread_barrier_wait(&b);            /* A */
  pthread_barrier_wait(&b);            /* B: both sent */
  r1 = sigtimedwait(&s, &si, &z); c1 = si.si_code;
  pthread_barrier_wait(&b);            /* C */
  pthread_barrier_wait(&b);            /* D: main took its one */
  errno = 0; r3 = sigtimedwait(&s, &si, &z); e3 = errno;
  return 0;
}
static int r4, r5;
static void *t3(void *a) {
  (void)a; sigset_t s; siginfo_t si; struct timespec z = {0, 0};
  sigemptyset(&s); sigaddset(&s, SIGUSR1);
  pthread_sigmask(SIG_UNBLOCK, &s, 0);
  pthread_barrier_wait(&b);            /* A */
  pthread_barrier_wait(&b);            /* B: sent */
  pthread_sigmask(SIG_BLOCK, &s, 0);
  r4 = sigtimedwait(&s, &si, &z);
  pthread_barrier_wait(&b);            /* C */
  return 0;
}
static void *t2(void *a) {
  (void)a; sigset_t s;
  sigemptyset(&s); sigaddset(&s, SIGUSR1);
  pthread_sigmask(SIG_UNBLOCK, &s, 0);
  ttid = syscall(SYS_gettid);
  pthread_barrier_wait(&b);            /* A */
  pthread_barrier_wait(&b);            /* B: both sent */
  return 0;
}
int main(void) {
  sigset_t s; siginfo_t si; struct timespec z = {0, 0}; pthread_t t;
  struct sigaction sa = {0};
  sa.sa_sigaction = h; sa.sa_flags = SA_SIGINFO;
  sigaction(SIGUSR1, &sa, 0);
  sigemptyset(&s); sigaddset(&s, SIGUSR1);
  sigprocmask(SIG_BLOCK, &s, 0);
  pthread_barrier_init(&b, 0, 2);
  pthread_create(&t, 0, t1, 0);
  pthread_barrier_wait(&b);
  syscall(SYS_tgkill, getpid(), ttid, SIGUSR1);
  kill(getpid(), SIGUSR1);
  pthread_barrier_wait(&b);
  pthread_barrier_wait(&b);
  int r2 = sigtimedwait(&s, &si, &z), c2 = si.si_code;
  pthread_barrier_wait(&b);
  pthread_join(t, 0);
  printf("round 1:\n");
  want("  T's first", r1, SIGUSR1);
  want("  its si_code SI_TKILL", c1, SI_TKILL);
  want("  main's", r2, SIGUSR1);
  want("  its si_code SI_USER", c2, SI_USER);
  want("  T's second", r3, -1);
  want("  EAGAIN", e3, EAGAIN);
  runs = 0;
  pthread_create(&t, 0, t2, 0);
  pthread_barrier_wait(&b);
  syscall(SYS_tgkill, getpid(), ttid, SIGUSR1);
  kill(getpid(), SIGUSR1);
  pthread_barrier_wait(&b);
  pthread_join(t, 0);
  printf("round 2:\n");
  want("  T's handler runs", runs, 2);
  want("  one SI_TKILL", (runs == 2) && (codes[0] == SI_TKILL || codes[1] == SI_TKILL), 1);
  want("  one SI_USER", (runs == 2) && (codes[0] == SI_USER || codes[1] == SI_USER), 1);
  runs = 0;
  pthread_create(&t, 0, t3, 0);
  pthread_barrier_wait(&b);
  kill(getpid(), SIGUSR1);
  pthread_barrier_wait(&b);
  pthread_barrier_wait(&b);
  r5 = sigtimedwait(&s, &si, &z);
  pthread_join(t, 0);
  printf("round 3:\n");
  want("  taken once in all", runs + (r4 == SIGUSR1) + (r5 == SIGUSR1), 1);
  return bad;
}
