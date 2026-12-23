/* ci-run verdict: exit 0. Linux's two queues of pending signals, the thread's own (raise, tkill) and the process's (kill), each
   keeping the first siginfo of a standard signal pending twice (legacy_queue): kill twice is one SI_USER, raise twice one
   SI_TKILL; kill and raise in either order are two, the thread's SI_TKILL taken first, then the process's SI_USER; a write's
   SIGPIPE is SI_USER, as pipe_write's send_sig gives it. crt held one queue and one code a signal (the reading of
   crt-signals-1223's notes; main's gcc 15.2: "kill, then raise: si_code -6", sigqueues.c). Checks itself. */
#define _GNU_SOURCE
#include <stdio.h>
#include <errno.h>
#include <signal.h>
#include <time.h>
#include <unistd.h>
static int bad;
static void want(const char *what, long long got, long long exp) {
  if (got != exp) { printf("BAD %s: %lld, want %lld\n", what, got, exp); bad = 1; } else printf("%s: %lld\n", what, got);
}
static sigset_t s;
static int take(void) {
  siginfo_t si;
  struct timespec z = {0, 0};
  int r = sigtimedwait(&s, &si, &z);
  return r < 0 ? -errno : si.si_code;
}
int main(void) {
  int p[2];
  sigemptyset(&s); sigaddset(&s, SIGUSR1); sigaddset(&s, SIGPIPE);
  sigprocmask(SIG_BLOCK, &s, 0);
  kill(getpid(), SIGUSR1); kill(getpid(), SIGUSR1);
  want("kill, kill: SI_USER", take(), SI_USER);
  want("  then none: EAGAIN", take(), -EAGAIN);
  raise(SIGUSR1); raise(SIGUSR1);
  want("raise, raise: SI_TKILL", take(), SI_TKILL);
  want("  then none: EAGAIN", take(), -EAGAIN);
  kill(getpid(), SIGUSR1); raise(SIGUSR1);
  want("kill, raise: the thread's SI_TKILL first", take(), SI_TKILL);
  want("  then the process's SI_USER", take(), SI_USER);
  raise(SIGUSR1); kill(getpid(), SIGUSR1);
  want("raise, kill: the thread's SI_TKILL first", take(), SI_TKILL);
  want("  then the process's SI_USER", take(), SI_USER);
  pipe(p);
  close(p[0]);
  want("a write with no reader: -1", write(p[1], "x", 1), -1);
  want("  EPIPE", errno, EPIPE);
  want("  SIGPIPE taken, SI_USER", take(), SI_USER);
  return bad;
}
