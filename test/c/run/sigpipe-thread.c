/* ci-run verdict: exit 0. SIGPIPE goes to the writing thread (Linux's send_sig to current): a worker that blocks it writes to a
   pipe with no reader, -1 EPIPE, the signal pending in the worker (its sigpending 1), not in main (0); a worker that does not
   block it runs the handler on itself (the review of 52a10acebd's sigpipe-thread.c; gcc 15.2 on Linux 7.3.9). Checks
   itself. */
#define _GNU_SOURCE
#include <stdio.h>
#include <errno.h>
#include <pthread.h>
#include <signal.h>
#include <unistd.h>
#include <sys/syscall.h>
static int bad;
static void want(const char *what, long long got, long long exp) {
  if (got != exp) { printf("BAD %s: %lld, want %lld\n", what, got, exp); bad = 1; } else printf("%s: %lld\n", what, got);
}
static volatile long htid;
static void on(int s) { (void)s; htid = syscall(SYS_gettid); }
static int p[2];
static long wtid, r1, e1, pw;
static void *w1(void *x) {
  (void)x;
  sigset_t u, q;
  sigemptyset(&u);
  sigaddset(&u, SIGPIPE);
  pthread_sigmask(SIG_BLOCK, &u, 0);
  errno = 0;
  r1 = write(p[1], "x", 1);
  e1 = errno;
  sigpending(&q);
  pw = sigismember(&q, SIGPIPE);
  return 0;
}
static void *w2(void *x) {
  (void)x;
  wtid = syscall(SYS_gettid);
  write(p[1], "x", 1);
  return 0;
}
int main(void) {
  signal(SIGPIPE, on);
  pipe(p);
  close(p[0]);
  pthread_t t;
  pthread_create(&t, 0, w1, 0);
  pthread_join(t, 0);
  sigset_t q;
  sigpending(&q);
  want("worker blocking it: write", r1, -1);
  want("its errno", e1, EPIPE);
  want("pending in the worker", pw, 1);
  want("pending in main", sigismember(&q, SIGPIPE), 0);
  htid = 0;
  pthread_create(&t, 0, w2, 0);
  pthread_join(t, 0);
  want("worker not blocking it: the handler on the worker", htid != 0 && htid == wtid, 1);
  return bad;
}
