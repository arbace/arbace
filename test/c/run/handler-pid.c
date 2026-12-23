/* ci-run verdict: exit 0. A handler's siginfo names the sender: kill's and raise's si_pid is the program's own pid and si_uid its
   user, whether the signal is delivered at once or was pending, and sigwaitinfo's too. crt left both 0 in the handler. Checks
   itself. */
#define _GNU_SOURCE
#include <signal.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
static int bad;
static void want(const char *what, int got, int exp) {
  if (got != exp) { printf("BAD %s: %d, want %d\n", what, got, exp); bad = 1; } else printf("%s: %d\n", what, got == exp);
}
static volatile sig_atomic_t runs, code, pid, uid;
static void on(int s, siginfo_t *i, void *u) { runs++; code = i->si_code; pid = i->si_pid; uid = i->si_uid; }
static void look(const char *what, int n, int c) {
  printf("%s\n", what);
  want("runs", runs, n); want("si_code", code, c); want("si_pid", pid, getpid()); want("si_uid", uid, getuid());
  pid = uid = -1;
}
int main(void) {
  struct sigaction a;
  memset(&a, 0, sizeof a);
  a.sa_sigaction = on;
  a.sa_flags = SA_SIGINFO;
  sigaction(SIGUSR1, &a, 0);
  kill(getpid(), SIGUSR1);
  look("kill", 1, SI_USER);
  raise(SIGUSR1);
  look("raise", 2, SI_TKILL);
  sigset_t set;
  sigemptyset(&set);
  sigaddset(&set, SIGUSR1);
  sigprocmask(SIG_BLOCK, &set, 0);
  kill(getpid(), SIGUSR1);
  want("blocked", runs, 2);
  sigprocmask(SIG_UNBLOCK, &set, 0);
  look("unblocked", 3, SI_USER);
  sigprocmask(SIG_BLOCK, &set, 0);
  kill(getpid(), SIGUSR1);
  siginfo_t w;
  memset(&w, -1, sizeof w);
  want("sigwaitinfo", sigwaitinfo(&set, &w), SIGUSR1);
  pid = w.si_pid; uid = w.si_uid; code = w.si_code;
  look("its siginfo", 3, SI_USER);
  return bad;
}
