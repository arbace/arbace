/* ci-run verdict: exit 0. A signal of the process sent between pthread_create and the new thread's first turn, while every
   thread blocks it: musl's pthread_create blocks the application's signals around clone, so the new thread starts with them
   blocked (the kernel's clone copies the creator's mask) and restores the creator's (SIGUSR1 blocked) itself; the signal stays
   pending in the process, its handler never run, sigpending showing it (the review of 52a10acebd's f5b.c; Linux: 0, 1). A new
   thread whose mask started empty took it (crt's NewTask with no mask: the handler once). Checks itself. */
#define _GNU_SOURCE
#include <stdio.h>
#include <pthread.h>
#include <signal.h>
#include <unistd.h>
static int bad;
static void want(const char *what, long long got, long long exp) {
  if (got != exp) { printf("BAD %s: %lld, want %lld\n", what, got, exp); bad = 1; } else printf("%s: %lld\n", what, got);
}
static volatile int calls;
static void on(int s) { (void)s; calls++; }
static void *run(void *x) { (void)x; return 0; }
int main(void) {
  signal(SIGUSR1, on);
  sigset_t u, p;
  sigemptyset(&u);
  sigaddset(&u, SIGUSR1);
  pthread_sigmask(SIG_BLOCK, &u, 0);
  pthread_t t;
  pthread_create(&t, 0, run, 0);
  kill(getpid(), SIGUSR1);
  pthread_join(t, 0);
  sigpending(&p);
  want("handler calls", calls, 0);
  want("pending", sigismember(&p, SIGUSR1), 1);
  return bad;
}
