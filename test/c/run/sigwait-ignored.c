/* ci-run verdict: exit 0. A blocked signal is never ignored (Linux's sig_ignored: blocked, or in the set a sigtimedwait waits
   for, it is made pending even under SIG_IGN or a default action of ignore), so sigpending shows it and sigtimedwait takes it;
   SIG_IGN set while one is pending discards it, blocked or not. crt dropped an ignored signal before it looked at the mask (the
   reading of crt-signals-1223, F4: sigwait-ignored.c, gcc "pending usr1 1 urg 1; taken 10 23"). Checks itself. */
#define _GNU_SOURCE
#include <stdio.h>
#include <signal.h>
#include <time.h>
static int bad;
static void want(const char *what, long long got, long long exp) {
  if (got != exp) { printf("BAD %s: %lld, want %lld\n", what, got, exp); bad = 1; } else printf("%s: %lld\n", what, got);
}
int main(void) {
  sigset_t b, p;
  struct timespec z = {0, 0};
  sigemptyset(&b); sigaddset(&b, SIGUSR1); sigaddset(&b, SIGURG);
  sigprocmask(SIG_BLOCK, &b, 0);
  signal(SIGUSR1, SIG_IGN);
  raise(SIGUSR1);
  raise(SIGURG);
  sigpending(&p);
  want("blocked, SIG_IGN: pending", sigismember(&p, SIGUSR1), 1);
  want("blocked, ignored by default (SIGURG): pending", sigismember(&p, SIGURG), 1);
  want("sigtimedwait takes", sigtimedwait(&b, 0, &z), SIGUSR1);
  want("  then", sigtimedwait(&b, 0, &z), SIGURG);
  raise(SIGUSR1);
  signal(SIGUSR1, SIG_IGN);
  sigpending(&p);
  want("SIG_IGN set again while pending: discarded", sigismember(&p, SIGUSR1), 0);
  sigprocmask(SIG_UNBLOCK, &b, 0);
  raise(SIGUSR1);
  sigprocmask(SIG_BLOCK, &b, 0);
  sigpending(&p);
  want("unblocked, SIG_IGN: discarded at once", sigismember(&p, SIGUSR1), 0);
  return bad;
}
