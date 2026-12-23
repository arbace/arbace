/* ci-run verdict: exit 0. mach-signals-1223: a real-time signal is queued each time it is sent, with its value; the lowest number
   first, each number in its order; a standard signal once. crt kept one bit a signal: three sigqueues ran the handler once, without
   a value (sigqueue itself was ENOSYS). RLIMIT_SIGPENDING at 0 refuses a queued one (EAGAIN) and lets kill's through, once. The
   same steps in machine code are test/core/kernel's mach-amd64-sigqueue.s and mach-amd64-siglimit.s, which the processor runs.
   Checks itself. */
#define _GNU_SOURCE
#include <errno.h>
#include <signal.h>
#include <stdio.h>
#include <string.h>
#include <sys/resource.h>
#include <sys/syscall.h>
#include <time.h>
#include <unistd.h>
static int bad;
static void want(const char *what, long long got, long long exp) {
  if (got != exp) { printf("BAD %s: %lld, want %lld\n", what, got, exp); bad = 1; } else printf("%s: %lld\n", what, got);
}
static char log_[512];
static void h(int s, siginfo_t *i, void *u) {
  (void)u;
  snprintf(log_ + strlen(log_), sizeof log_ - strlen(log_), "%d:%d:%d ", s - (s >= 34 ? SIGRTMIN : 0), i->si_code, i->si_code == SI_QUEUE ? i->si_value.sival_int : i->si_pid == getpid());
}
static void ran(const char *what, const char *exp) {
  if (strcmp(log_, exp)) { printf("BAD %s: %s, want %s\n", what, log_, exp); bad = 1; } else printf("%s: %s\n", what, log_);
  log_[0] = 0;
}
static int send(int s, int v) { union sigval x; x.sival_ptr = 0; x.sival_int = v; return sigqueue(getpid(), s, x) ? -errno : 0; }
int main(void) {
  int a = SIGRTMIN, b = SIGRTMIN + 2;
  sigset_t m, o, p;
  siginfo_t i;
  struct timespec none = {0, 0};
  struct sigaction sa;
  memset(&sa, 0, sizeof sa);
  sa.sa_sigaction = h;
  sa.sa_flags = SA_SIGINFO;
  sigfillset(&sa.sa_mask);
  sigaction(a, &sa, 0); sigaction(b, &sa, 0); sigaction(SIGUSR1, &sa, 0);
  sigemptyset(&m); sigaddset(&m, a); sigaddset(&m, b); sigaddset(&m, SIGUSR1);

  sigprocmask(SIG_BLOCK, &m, &o);
  want("sent", send(b, 1) | send(a, 2) | send(a, 3) | send(a, 4) | kill(getpid(), a) | send(SIGUSR1, 5) | send(SIGUSR1, 6), 0);
  sigprocmask(SIG_SETMASK, &o, 0);
  ran("queued", "10:-1:5 0:-1:2 0:-1:3 0:-1:4 0:0:1 2:-1:1 ");
  sigpending(&p);
  want("left", sigismember(&p, a) | sigismember(&p, b), 0);

  sigprocmask(SIG_BLOCK, &m, &o);
  send(b, 1); send(a, 2); send(a, 3);
  want("wait", sigwaitinfo(&m, &i) - SIGRTMIN, 0); want("  value", i.si_value.sival_int, 2);
  sigpending(&p); want("  still pending", sigismember(&p, a), 1);
  want("wait", sigwaitinfo(&m, &i) - SIGRTMIN, 0); want("  value", i.si_value.sival_int, 3);
  want("wait", sigwaitinfo(&m, &i) - SIGRTMIN, 2); want("  value", i.si_value.sival_int, 1);
  want("none", sigtimedwait(&m, &i, &none), -1); want("  errno", errno, EAGAIN);

  /* an action that ignores it drops them all */
  send(a, 1); send(a, 2); signal(a, SIG_IGN); sigaction(a, &sa, 0);
  want("dropped", sigtimedwait(&m, &i, &none), -1);

  struct rlimit l;
  want("getrlimit", getrlimit(RLIMIT_SIGPENDING, &l), 0);
  l.rlim_cur = 0;
  want("setrlimit", setrlimit(RLIMIT_SIGPENDING, &l), 0);
  want("refused", send(a, 1), -EAGAIN);
  want("raise", raise(a) ? errno : 0, EAGAIN);
  want("kill", kill(getpid(), a) | kill(getpid(), a) | raise(SIGUSR1), 0);
  sigprocmask(SIG_SETMASK, &o, 0);
  ran("without a siginfo", "10:0:0 0:0:0 ");

  /* a size that is not 8 is refused, whatever it is, and changes nothing after it (the review of mach-signals-1223: crt had one of its own) */
  char old[64];
  long sizes[] = {0, 4, 16, 0x46524d68};
  for (int k = 0; k < 4; k++) {
    want("rt_sigaction's size", syscall(SYS_rt_sigaction, SIGUSR1, 0, old, sizes[k]) ? errno : 0, EINVAL);
    want("rt_sigprocmask's size", syscall(SYS_rt_sigprocmask, 0, 0, old, sizes[k]) ? errno : 0, EINVAL);
  }
  kill(getpid(), SIGUSR1); kill(getpid(), SIGUSR1);
  ran("unblocked again", "10:0:1 10:0:1 ");
  return bad;
}
