/* ci-run verdict: exit 0. A signal under SIG_IGN that the thread does not block but waits for in sigtimedwait, sent by another
   thread's pthread_kill: Linux's sig_ignored looks at blocked and real_blocked (the mask before the wait), not at the set waited
   for, so the signal is dropped and sigtimedwait times out, EAGAIN, nothing pending (the reading of crt-signals-1223:
   waitset-unblocked.c, gcc 15.2 "took -1 errno 11; pending 0"). Checks itself. */
#define _GNU_SOURCE
#include <errno.h>
#include <pthread.h>
#include <signal.h>
#include <stdio.h>
#include <time.h>
#include <unistd.h>
static int bad;
static void want(const char *what, long long got, long long exp) {
  if (got != exp) { printf("BAD %s: %lld, want %lld\n", what, got, exp); bad = 1; } else printf("%s: %lld\n", what, got);
}
static pthread_t mainth;
static void *sender(void *a) {
  struct timespec d = {0, 200000000};
  (void)a;
  nanosleep(&d, 0);
  pthread_kill(mainth, SIGUSR1);
  return 0;
}
int main(void) {
  sigset_t w, p;
  pthread_t t;
  struct timespec to = {1, 0};
  int r, e;
  signal(SIGUSR1, SIG_IGN);
  mainth = pthread_self();
  sigemptyset(&w); sigaddset(&w, SIGUSR1);
  pthread_create(&t, 0, sender, 0);
  r = sigtimedwait(&w, 0, &to);
  e = r < 0 ? errno : 0;
  pthread_join(t, 0);
  sigpending(&p);
  want("sigtimedwait for an ignored signal it did not block: -1", r, -1);
  want("  EAGAIN", e, EAGAIN);
  want("  nothing pending", sigismember(&p, SIGUSR1), 0);
  return bad;
}
