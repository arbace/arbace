/* ci-run verdict: exit 0. SIGCHLD when a child ends, as Linux's do_notify_parent sends it: a handler gets the child's pid, its
   status and how it ended (CLD_EXITED, CLD_KILLED), si_uid the user's; it ends a pause, a sleep, a sigsuspend, and a read of the
   pipe it writes; a spin without a system call sees it; the child stays to be waited for, and a wait for that child gives it and
   never EINTR, its handler run by then; blocked, it is pending once for two children, the first's siginfo, and sigtimedwait takes
   it; by default it is ignored and interrupts nothing; under SIG_IGN and SA_NOCLDWAIT the child is gone by itself, a wait ECHILD.
   crt sent none. Runs /bin/sh and /bin/sleep. Checks itself. */
#define _GNU_SOURCE
#include <errno.h>
#include <signal.h>
#include <spawn.h>
#include <stdio.h>
#include <string.h>
#include <sys/wait.h>
#include <time.h>
#include <unistd.h>
extern char **environ;
static int bad;
static void want(const char *what, long long got, long long exp) {
  if (got != exp) { printf("BAD %s: %lld, want %lld\n", what, got, exp); bad = 1; } else printf("%s: ok\n", what);
}
static volatile sig_atomic_t runs, code, pid, uid, status;
static int self[2];
static void on(int s, siginfo_t *i, void *u) {
  int e = errno;
  runs++; code = i->si_code; pid = i->si_pid; uid = i->si_uid; status = i->si_status;
  write(self[1], "x", 1);
  errno = e;
}
static pid_t sh(const char *cmd) {
  char *a[] = {"sh", "-c", (char *)cmd, 0};
  pid_t p = -1;
  posix_spawnattr_t at;
  sigset_t none;
  sigemptyset(&none);
  posix_spawnattr_init(&at);
  posix_spawnattr_setsigmask(&at, &none);
  posix_spawnattr_setflags(&at, POSIX_SPAWN_SETSIGMASK);
  want("spawn", posix_spawn(&p, "/bin/sh", 0, &at, a, environ), 0);
  return p;
}
static void act(void (*h)(int, siginfo_t *, void *), int flags) {
  struct sigaction a;
  memset(&a, 0, sizeof a);
  a.sa_sigaction = h;
  a.sa_flags = flags;
  sigaction(SIGCHLD, &a, 0);
}
static void saw(int n, int c, pid_t p, int st) {
  want("  handlers run", runs, n); want("  si_code", code, c); want("  si_pid", pid, p); want("  si_uid", uid, getuid());
  want("  si_status", status, st);
}
static int nap(int ms) { struct timespec t = {ms / 1000, ms % 1000 * 1000000L}; return nanosleep(&t, 0) ? errno : 0; }
int main(void) {
  int st;
  char c;
  pid_t p, q;
  sigset_t set, old, none;
  siginfo_t i;
  struct timespec ten = {10, 0}, zero = {0, 0};
  sigemptyset(&none);
  sigemptyset(&set);
  sigaddset(&set, SIGCHLD);
  pipe(self);

  p = sh("sleep 0.2");
  want("by default a sleep is not interrupted", nap(500), 0);
  want("and the child waits", waitpid(p, &st, WNOHANG), p);

  act(on, SA_SIGINFO);
  p = sh("sleep 0.2; exit 7");
  errno = 0;
  want("pause", pause() == -1 && errno == EINTR, 1);
  saw(1, CLD_EXITED, p, 7);
  want("the child is still there", kill(p, 0), 0);
  want("waitpid", waitpid(-1, &st, 0), p);
  want("its status", WIFEXITED(st) && WEXITSTATUS(st) == 7, 1);

  p = sh("sleep 0.2; kill -9 $$");
  want("a sleep", nap(10000), EINTR);
  saw(2, CLD_KILLED, p, SIGKILL);
  want("waitpid WNOHANG", waitpid(p, &st, WNOHANG), p);
  want("its signal", WIFSIGNALED(st) && WTERMSIG(st) == SIGKILL, 1);

  p = sh("sleep 0.2; exit 3");
  want("a wait for the child itself", waitpid(p, &st, 0), p);
  saw(3, CLD_EXITED, p, 3);
  p = sh("sleep 0.2; exit 4");
  want("a wait for any child", waitpid(-1, &st, 0), p);
  saw(4, CLD_EXITED, p, 4);

  p = sh("sleep 0.2; exit 5");
  while (runs == 4) ;
  saw(5, CLD_EXITED, p, 5);
  waitpid(p, &st, 0);

  p = sh("sleep 5");
  q = sh("sleep 0.2");
  errno = 0;
  want("another child's end interrupts a wait", waitpid(p, &st, 0) == -1 && errno == EINTR, 1);
  want("waitpid", waitpid(q, &st, 0), q);
  act(on, SA_SIGINFO | SA_RESTART);
  kill(p, SIGTERM);
  want("waitpid", waitpid(p, &st, 0), p);
  saw(7, CLD_KILLED, p, SIGTERM);

  while (runs > 0) { read(self[0], &c, 1); runs--; }
  p = sh("sleep 0.2");
  want("a read of the pipe the handler writes", read(self[0], &c, 1), 1);
  saw(1, CLD_EXITED, p, 0);
  waitpid(p, &st, 0);

  sigprocmask(SIG_BLOCK, &set, &old);
  p = sh("exit 1");
  want("two children", nap(300), 0);
  q = sh("exit 2");
  nap(300);
  want("blocked", runs, 1);
  want("sigsuspend", sigsuspend(&none), -1);
  saw(2, CLD_EXITED, p, 1);
  want("the elder first", waitpid(-1, &st, 0), p);
  want("then the other", waitpid(-1, &st, 0), q);
  want("then none", waitpid(-1, &st, 0) == -1 && errno == ECHILD, 1);
  act(0, 0);
  p = sh("sleep 0.2; exit 6");
  want("sigtimedwait", sigtimedwait(&set, &i, &ten), SIGCHLD);
  want("  si_code", i.si_code, CLD_EXITED);
  want("  si_pid", i.si_pid, p);
  want("  si_status", i.si_status, 6);
  want("pending no more", sigtimedwait(&set, &i, &zero) == -1 && errno == EAGAIN, 1);
  waitpid(p, &st, 0);
  sigprocmask(SIG_SETMASK, &old, 0);

  signal(SIGCHLD, SIG_IGN);
  p = sh("sleep 0.2");
  errno = 0;
  want("ignored, a wait lasts to the end and finds none", waitpid(p, &st, 0) == -1 && errno == ECHILD, 1);
  runs = 0;
  act(on, SA_SIGINFO | SA_NOCLDWAIT);
  p = sh("sleep 0.2; exit 8");
  nap(1000);
  saw(1, CLD_EXITED, p, 8);
  want("SA_NOCLDWAIT leaves none", waitpid(-1, &st, 0) == -1 && errno == ECHILD, 1);
  return bad;
}
