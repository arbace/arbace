/* ci-run verdict: exit 0. Linux's two queues as a handler sees them: SIGUSR1 blocked, sent twice, then unblocked. kill and raise
   in either order run the handler twice, the thread's queue first (si_code SI_TKILL, then SI_USER); kill twice or raise twice
   once. crt held one queue, and its handlers' siginfo had si_code 0 whatever sent the signal (main's sigqueues.c, gcc 15.2:
   "kill, raise: 2 run(s), codes -6 0"). Checks itself. */
#define _GNU_SOURCE
#include <signal.h>
#include <stdio.h>
#include <unistd.h>
static int bad;
static void want(const char *what, long long got, long long exp) {
  if (got != exp) { printf("BAD %s: %lld, want %lld\n", what, got, exp); bad = 1; } else printf("%s: %lld\n", what, got);
}
static volatile int n, codes[8];
static void h(int s, siginfo_t *i, void *u) { (void)s; (void)u; if (n < 8) codes[n] = i->si_code; n++; }
static void round_(const char *w, int a, int b, int runs, int c0, int c1) {
  sigset_t m, o;
  sigemptyset(&m); sigaddset(&m, SIGUSR1);
  n = 0; codes[0] = codes[1] = 99;
  sigprocmask(SIG_BLOCK, &m, &o);
  if (a == 0) kill(getpid(), SIGUSR1); else raise(SIGUSR1);
  if (b == 0) kill(getpid(), SIGUSR1); else raise(SIGUSR1);
  sigprocmask(SIG_SETMASK, &o, 0);
  printf("%s: ", w);
  want("runs", n, runs);
  want("  the first's si_code", codes[0], c0);
  if (runs > 1) want("  the second's si_code", codes[1], c1);
}
int main(void) {
  struct sigaction sa = {0};
  sa.sa_sigaction = h;
  sa.sa_flags = SA_SIGINFO;
  sigaction(SIGUSR1, &sa, 0);
  round_("kill, raise", 0, 1, 2, SI_TKILL, SI_USER);
  round_("raise, kill", 1, 0, 2, SI_TKILL, SI_USER);
  round_("kill, kill", 0, 0, 1, SI_USER, 0);
  round_("raise, raise", 1, 1, 1, SI_TKILL, 0);
  return bad;
}
