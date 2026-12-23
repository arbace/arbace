/* ci-run verdict: exit 0. A standard signal made pending twice keeps its first siginfo (Linux's legacy_queue drops the second):
   kill then raise gives si_code SI_USER, raise then kill SI_TKILL; SIGPIPE of a write to a pipe with no reader is SI_USER, as
   pipe_write's send_sig gives it. crt kept the last signal's code and gave SIGPIPE SI_TKILL (the reading of crt-signals-1223's
   smaller notes). Checks itself. */
#define _GNU_SOURCE
#include <stdio.h>
#include <errno.h>
#include <signal.h>
#include <unistd.h>
static int bad;
static void want(const char *what, long long got, long long exp) {
  if (got != exp) { printf("BAD %s: %lld, want %lld\n", what, got, exp); bad = 1; } else printf("%s: %lld\n", what, got);
}
int main(void) {
  sigset_t s;
  siginfo_t si;
  int p[2];
  sigemptyset(&s); sigaddset(&s, SIGUSR1); sigaddset(&s, SIGPIPE);
  sigprocmask(SIG_BLOCK, &s, 0);
  kill(getpid(), SIGUSR1);
  raise(SIGUSR1);
  want("kill, then raise: the signal", sigwaitinfo(&s, &si), SIGUSR1);
  want("  si_code SI_USER", si.si_code, SI_USER);
  raise(SIGUSR1);
  kill(getpid(), SIGUSR1);
  want("raise, then kill: the signal", sigwaitinfo(&s, &si), SIGUSR1);
  want("  si_code SI_TKILL", si.si_code, SI_TKILL);
  pipe(p);
  close(p[0]);
  want("a write with no reader: -1", write(p[1], "x", 1), -1);
  want("  EPIPE", errno, EPIPE);
  want("  SIGPIPE pending, taken", sigwaitinfo(&s, &si), SIGPIPE);
  want("  si_code SI_USER", si.si_code, SI_USER);
  return bad;
}
