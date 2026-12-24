/* ci-run verdict: exit 0. A handler runs during a futex wait (FUTEX_WAIT, no timeout), on the waiting thread: under SA_RESTART
   the wait is made again and ends at the wake (0), without it the wait answers EINTR, as Linux's futex_wait answers
   -ERESTARTSYS; and the main thread's pthread_join, interrupted by another thread's pthread_kill, runs the handler and still
   joins. crt ran such a handler on the sender's thread and the wait never saw it (leftovers-1223 row 3; the coordinator's row
   of a handler during a futex wait then restarted). Checks itself (gcc's run on x86-64 to confirm). */
#define _GNU_SOURCE
#include <stdio.h>
#include <errno.h>
#include <pthread.h>
#include <signal.h>
#include <unistd.h>
#include <sys/syscall.h>
#define FUTEX_WAIT_PRIVATE 128 /* linux/futex.h: FUTEX_WAIT | FUTEX_PRIVATE_FLAG */
#define FUTEX_WAKE_PRIVATE 129
static int bad;
static void want(const char *what, long long got, long long exp) {
  if (got != exp) { printf("BAD %s: %lld, want %lld\n", what, got, exp); bad = 1; } else printf("%s: %lld\n", what, got);
}
static pthread_t w, m;
static volatile int who, ran;
static void h(int s) {
  (void)s;
  ran++;
  who = pthread_equal(pthread_self(), w) ? 1 : pthread_equal(pthread_self(), m) ? 2 : 3;
}
static int word;
static long r;
static void *waiter(void *a) {
  (void)a;
  r = syscall(SYS_futex, &word, FUTEX_WAIT_PRIVATE, 0, 0, 0, 0);
  if (r < 0) r = -errno;
  return 0;
}
static void round_(const char *name, int flags) {
  struct sigaction sa = {0};
  sa.sa_handler = h;
  sa.sa_flags = flags;
  sigaction(SIGUSR1, &sa, 0);
  who = ran = 0; r = 1; word = 0;
  pthread_create(&w, 0, waiter, 0);
  usleep(100000);
  pthread_kill(w, SIGUSR1);
  usleep(100000);
  __atomic_store_n(&word, 1, __ATOMIC_SEQ_CST);
  syscall(SYS_futex, &word, FUTEX_WAKE_PRIVATE, 1, 0, 0, 0);
  pthread_join(w, 0);
  printf("%s\n", name);
  want("  the handler ran once", ran, 1);
  want("  on the waiting thread", who, 1);
  want("  the wait", r, (flags & SA_RESTART) ? 0 : -EINTR);
}
static void *sleeper(void *a) {
  (void)a;
  usleep(200000);
  return (void *)42;
}
static void *killer(void *a) {
  (void)a;
  usleep(100000);
  pthread_kill(m, SIGUSR1);
  return 0;
}
int main(void) {
  pthread_t s, k;
  void *res = 0;
  struct sigaction sa = {0};
  m = pthread_self();
  round_("futex wait, SA_RESTART", SA_RESTART);
  round_("futex wait", 0);
  sa.sa_handler = h;
  sigaction(SIGUSR1, &sa, 0);
  who = ran = 0;
  pthread_create(&s, 0, sleeper, 0);
  pthread_create(&k, 0, killer, 0);
  printf("pthread_join, the main thread interrupted\n");
  want("  the join", pthread_join(s, &res), 0);
  want("  its result", (long)res, 42);
  want("  the handler ran once", ran, 1);
  want("  on the main thread", who, 2);
  pthread_join(k, 0);
  return bad;
}
