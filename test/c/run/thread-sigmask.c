/* ci-run verdict: exit 0. Each thread's signal mask and pending set (F5, the review of b0cac56b92): (a) another thread's
   sigprocmask during main's ppoll is kept, and main's own mask has none of it (the review's pollx.c, part 5: 1, 0); (b) a
   thread's sigprocmask is not main's; (c) pthread_kill of a signal the thread blocks stays pending in that thread (its
   sigpending 1, main's 0), its handler run on that thread once when it unblocks it; (d) kill of the process by main, which
   blocks the signal, runs the handler on a thread that does not block it; (e) a signal every thread blocks stays pending in the
   process (sigpending 1 in each), its handler run by the first thread that unblocks it. crt held one mask and one pending set
   for the program. Checks itself (gcc's run on x86-64 to confirm). */
#define _GNU_SOURCE
#include <stdio.h>
#include <poll.h>
#include <pthread.h>
#include <sched.h>
#include <signal.h>
#include <string.h>
#include <unistd.h>
static int bad;
static void want(const char *what, long long got, long long exp) {
  if (got != exp) { printf("BAD %s: %lld, want %lld\n", what, got, exp); bad = 1; } else printf("%s: %lld\n", what, got);
}
static volatile int calls, step, bmask_after = -1, started, tpend = -1, dcalls = -1;
static pthread_t ran_on;
static void on_sig(int s) { (void)s; calls++; ran_on = pthread_self(); }
static int has(int sig) { sigset_t now; sigprocmask(SIG_BLOCK, 0, &now); return sigismember(&now, sig); }
static int pend(int sig) { sigset_t p; sigpending(&p); return sigismember(&p, sig); }
static void until(int n) { while (step < n) usleep(1000); }
static void *masker(void *x) {
  (void)x;
  sigset_t u;
  sigemptyset(&u);
  sigaddset(&u, SIGUSR2);
  sigprocmask(SIG_BLOCK, &u, 0); /* this thread blocks SIGUSR2 while main is in ppoll */
  started = 1;
  usleep(300000); /* main's ppoll returns meanwhile */
  bmask_after = has(SIGUSR2);
  return 0;
}
static void *worker(void *x) {
  (void)x;
  sigset_t u;
  sigemptyset(&u);
  sigaddset(&u, SIGUSR1);
  pthread_sigmask(SIG_BLOCK, &u, 0);
  step = 1;
  until(2); /* (c) main sent SIGUSR1 to this thread */
  tpend = pend(SIGUSR1);
  step = 3;
  until(4);
  pthread_sigmask(SIG_UNBLOCK, &u, 0); /* its handler runs here */
  step = 5;
  until(6); /* (d) waits, SIGUSR2 not blocked, while main kills the process */
  dcalls = calls; /* its handler ran in this wait, before the thread's next sigprocmask */
  sigemptyset(&u);
  sigaddset(&u, SIGTERM);
  pthread_sigmask(SIG_BLOCK, &u, 0);
  step = 7;
  until(8); /* (e) every thread blocks SIGTERM */
  tpend = pend(SIGTERM);
  step = 9;
  until(10);
  return 0;
}
int main(void) {
  struct sigaction sa;
  memset(&sa, 0, sizeof sa);
  sa.sa_handler = on_sig;
  sigaction(SIGUSR1, &sa, 0);
  sigaction(SIGUSR2, &sa, 0);
  sigaction(SIGTERM, &sa, 0);
  int p[2];
  pipe(p);
  sigset_t none, u2, t;
  sigemptyset(&none);
  pthread_t m;
  pthread_create(&m, 0, masker, 0);
  while (!started) sched_yield();
  struct timespec ts = {0, 100000000};
  int r = ppoll(&(struct pollfd){p[0], POLLIN, 0}, 1, &ts, &none);
  pthread_join(m, 0);
  want("(a) ppoll", r, 0);
  want("(a) the other thread's SIGUSR2 block kept", bmask_after, 1);
  want("(a) main's own mask has SIGUSR2", has(SIGUSR2), 0);

  pthread_t w;
  pthread_create(&w, 0, worker, 0);
  until(1);
  want("(b) the worker's SIGUSR1 block is not main's", has(SIGUSR1), 0);
  pthread_kill(w, SIGUSR1);
  want("(c) blocked by the worker: no handler yet", calls, 0);
  want("(c) not pending in main", pend(SIGUSR1), 0);
  step = 2;
  until(3);
  want("(c) pending in the worker", tpend, 1);
  want("(c) still no handler", calls, 0);
  step = 4;
  until(5);
  want("(c) the handler once, when the worker unblocked it", calls, 1);
  want("(c) on the worker", pthread_equal(ran_on, w) != 0, 1);

  sigemptyset(&u2);
  sigaddset(&u2, SIGUSR2);
  pthread_sigmask(SIG_BLOCK, &u2, 0);
  ran_on = pthread_self();
  kill(getpid(), SIGUSR2);
  step = 6;
  until(7);
  want("(d) the process's SIGUSR2, main blocking it: the handler", calls, 2);
  want("(d) on the worker", pthread_equal(ran_on, w) != 0, 1);
  want("(d) in the worker's wait, before its next sigprocmask", dcalls, 2);
  want("(d) not pending in main", pend(SIGUSR2), 0);

  sigemptyset(&t);
  sigaddset(&t, SIGTERM);
  pthread_sigmask(SIG_BLOCK, &t, 0);
  kill(getpid(), SIGTERM);
  want("(e) every thread blocks SIGTERM: no handler", calls, 2);
  want("(e) pending in main", pend(SIGTERM), 1);
  step = 8;
  until(9);
  want("(e) pending in the worker", tpend, 1);
  pthread_sigmask(SIG_UNBLOCK, &t, 0);
  want("(e) main unblocks it: the handler", calls, 3);
  want("(e) on main", pthread_equal(ran_on, pthread_self()) != 0, 1);
  want("(e) no longer pending", pend(SIGTERM), 0);
  step = 10;
  pthread_join(w, 0);
  return bad;
}
