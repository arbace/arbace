/* ci-run verdict: exit 0. A signal mask is each thread's (F5, the review of b0cac56b92: crt held one mask for the program): a
   thread made by pthread_create starts with its creator's mask, and keeps it while main waits in ppoll with an empty mask; its
   own sigprocmask during main's ppoll is kept after it (the review's maskx.c; gcc 15.2 on Linux 7.3.9: ppoll 0, then 1 and 1).
   crt answered 0 (ppoll's empty mask was the program's) and 0 (ppoll gave back main's mask over the thread's). Checks itself.
   */
#define _GNU_SOURCE
#include <stdio.h>
#include <poll.h>
#include <pthread.h>
#include <signal.h>
#include <unistd.h>
static int bad;
static void want(const char *what, long long got, long long exp) {
  if (got != exp) { printf("BAD %s: %lld, want %lld\n", what, got, exp); bad = 1; } else printf("%s: %lld\n", what, got);
}
static volatile int after = -1, during = -1;
static void *masker(void *x) {
  (void)x;
  sigset_t u, now;
  sigemptyset(&u);
  sigaddset(&u, SIGUSR2);
  usleep(50000); /* main is inside ppoll now */
  sigprocmask(SIG_BLOCK, 0, &now);
  during = sigismember(&now, SIGTERM); /* main blocked SIGTERM; ppoll's mask is empty */
  sigprocmask(SIG_BLOCK, &u, 0);
  usleep(200000); /* main's ppoll has returned */
  sigprocmask(SIG_BLOCK, 0, &now);
  after = sigismember(&now, SIGUSR2);
  return 0;
}
int main(void) {
  sigset_t t, none;
  sigemptyset(&t);
  sigaddset(&t, SIGTERM);
  sigemptyset(&none);
  pthread_sigmask(SIG_BLOCK, &t, 0); /* inherited by the thread */
  int p[2];
  pipe(p);
  pthread_t m;
  pthread_create(&m, 0, masker, 0);
  struct timespec ts = {0, 120000000};
  int r = ppoll(&(struct pollfd){p[0], POLLIN, 0}, 1, &ts, &none);
  pthread_join(m, 0);
  want("ppoll", r, 0);
  want("the thread's inherited SIGTERM block, during main's ppoll", during, 1);
  want("the thread's SIGUSR2 block, after main's ppoll", after, 1);
  sigset_t now;
  sigprocmask(SIG_BLOCK, 0, &now);
  want("main's mask after its ppoll: SIGTERM", sigismember(&now, SIGTERM), 1);
  want("main's mask: no SIGUSR2", sigismember(&now, SIGUSR2), 0);
  return bad;
}
