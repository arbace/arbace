/* ci-run verdict: exit 0. A handler's signal mask as Linux's handle_signal and rt_sigreturn keep it: its own signal (not under
   SA_NODEFER) and sa_mask's blocked while it runs, the old mask back after; signals pending together delivered lowest first,
   each handler's frame on the last's, so the highest runs first ("bai"); an interval timer's expiries during a long handler
   coalesce, the handler never nested; SIG_IGN set while a signal is pending discards it. crt blocked nothing around an
   asynchronous handler (the reading of crt-signals-1223, F1, O2, O3: mask-in-handler.c, nest.c, basics.c). Checks itself. */
#include <stdio.h>
#include <string.h>
#include <signal.h>
#include <sys/time.h>
static int bad;
static void want(const char *what, long long got, long long exp) {
  if (got != exp) { printf("BAD %s: %lld, want %lld\n", what, got, exp); bad = 1; } else printf("%s: %lld\n", what, got);
}
static void wants(const char *what, const char *got, const char *exp) {
  if (strcmp(got, exp)) { printf("BAD %s: %s, want %s\n", what, got, exp); bad = 1; } else printf("%s: %s\n", what, got);
}
static int in1, in2, nd;
static void h(int s) {
  sigset_t cur;
  sigprocmask(SIG_BLOCK, 0, &cur);
  in1 = sigismember(&cur, SIGUSR1);
  in2 = sigismember(&cur, SIGUSR2);
  (void)s;
}
static void hn(int s) { sigset_t cur; sigprocmask(SIG_BLOCK, 0, &cur); nd = sigismember(&cur, SIGUSR1); (void)s; }
static char log_[64];
static int k;
static void hl(int s) { log_[k++] = s == SIGUSR1 ? 'a' : s == SIGUSR2 ? 'b' : s == SIGINT ? 'i' : '?'; }
static void hr(int s) { log_[k++] = '('; raise(SIGUSR2); log_[k++] = ')'; (void)s; }
static volatile int depth, maxd, n;
static volatile long sink;
static void ht(int s) {
  (void)s;
  if (++depth > maxd) maxd = depth;
  for (long i = 0; i < 300000 && depth < 20; i++) sink += i;
  if (++n == 3) {
    struct itimerval z = {{0, 0}, {0, 0}};
    setitimer(ITIMER_REAL, &z, 0);
  }
  depth--;
}
static void reset(void) { k = 0; memset(log_, 0, sizeof log_); }
int main(void) {
  struct sigaction sa = {0};
  sigset_t cur, b, p;
  sa.sa_handler = h;
  sigaddset(&sa.sa_mask, SIGUSR2);
  sigaction(SIGUSR1, &sa, 0);
  raise(SIGUSR1);
  want("in its handler: SIGUSR1 blocked", in1, 1);
  want("  sa_mask's SIGUSR2 blocked", in2, 1);
  sigprocmask(SIG_BLOCK, 0, &cur);
  want("  after: SIGUSR1 blocked", sigismember(&cur, SIGUSR1), 0);
  want("  after: SIGUSR2 blocked", sigismember(&cur, SIGUSR2), 0);
  sa.sa_handler = hn;
  sa.sa_flags = SA_NODEFER;
  sigemptyset(&sa.sa_mask);
  sigaction(SIGUSR1, &sa, 0);
  raise(SIGUSR1);
  want("SA_NODEFER: SIGUSR1 blocked in its handler", nd, 0);
  signal(SIGUSR1, hl); signal(SIGUSR2, hl); signal(SIGINT, hl);
  sigemptyset(&b); sigaddset(&b, SIGUSR1); sigaddset(&b, SIGUSR2); sigaddset(&b, SIGINT);
  sigprocmask(SIG_BLOCK, &b, 0);
  raise(SIGUSR1); raise(SIGUSR1);
  sigprocmask(SIG_UNBLOCK, &b, 0);
  wants("blocked, raised twice", log_, "a");
  reset();
  sigprocmask(SIG_BLOCK, &b, 0);
  raise(SIGUSR2); raise(SIGINT); raise(SIGUSR1);
  sigprocmask(SIG_UNBLOCK, &b, 0);
  wants("three pending, the highest's handler first", log_, "bai");
  reset();
  signal(SIGUSR1, hr);
  raise(SIGUSR1);
  wants("a handler raises another", log_, "(b)");
  reset();
  signal(SIGUSR1, hl);
  sigprocmask(SIG_BLOCK, &b, 0);
  raise(SIGUSR1);
  signal(SIGUSR1, SIG_IGN);
  sigpending(&p);
  want("SIG_IGN while pending: still pending", sigismember(&p, SIGUSR1), 0);
  signal(SIGUSR1, hl);
  sigprocmask(SIG_UNBLOCK, &b, 0);
  wants("  delivered after", log_, "");
  signal(SIGALRM, ht);
  {
    struct itimerval t = {{0, 1000}, {0, 1000}};
    setitimer(ITIMER_REAL, &t, 0);
  }
  while (n < 3)
    ;
  want("a 1 ms timer's handler longer than 1 ms: the deepest", maxd, 1);
  return bad;
}
