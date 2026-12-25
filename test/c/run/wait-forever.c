/* ci-run verdict: exit 0. A wait for a signal that nothing in the program can send (one thread, no timer armed, no child):
   Linux waits for one from outside, which crt never sees, so the program ends by name, crt's deadlock fault: its words on the
   standard error and SIGABRT's status 134 (doc/c/SPEC.md's limits). pause, sigsuspend, sigwait and sigwaitinfo each in a process
   of its own (this program again), whose status the parent checks: before, the call answered EFAULT at once and the program ran
   on (each child's status 1; crt-wait-forever-1224). The parent's own waits, which can end, first: a signal pending ends
   sigsuspend (EINTR, its handler run) and sigwait. No run on Linux: there each child waits for ever. */
#include <errno.h>
#include <signal.h>
#include <spawn.h>
#include <stdio.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>
extern char **environ;
static volatile int ran;
static void h(int s) { ran += s; }
int main(int argc, char **argv) {
  sigset_t set, none;
  int sig = 0;
  sigemptyset(&none);
  sigemptyset(&set);
  sigaddset(&set, SIGUSR1);
  signal(SIGUSR1, h);
  signal(SIGTERM, h);
  if (argc > 1) {
    switch (argv[1][0]) {
      case 'p': pause(); break;
      case 's': sigsuspend(&none); break;
      case 'w': sigprocmask(SIG_BLOCK, &set, 0); sigwait(&set, &sig); break;
      case 'i': sigprocmask(SIG_BLOCK, &set, 0); sigwaitinfo(&set, 0); break;
    }
    return 1;
  }
  sigprocmask(SIG_BLOCK, &set, 0);
  raise(SIGUSR1);
  if (sigsuspend(&none) != -1 || errno != EINTR || ran != SIGUSR1) return 2;
  raise(SIGUSR1);
  if (sigwait(&set, &sig) != 0 || sig != SIGUSR1 || ran != SIGUSR1) return 3;
  sigprocmask(SIG_UNBLOCK, &set, 0);
  for (const char *w = "pswi"; *w; w++) {
    char a[2] = {*w, 0}, *av[] = {argv[0], a, 0};
    pid_t p;
    int st;
    if (posix_spawn(&p, argv[0], 0, 0, av, environ) != 0) return 4;
    if (waitpid(p, &st, 0) != p) return 5;
    printf("%c %d\n", *w, WIFEXITED(st) ? WEXITSTATUS(st) : WIFSIGNALED(st) ? 128 + WTERMSIG(st) : -1);
    if (!(WIFEXITED(st) && WEXITSTATUS(st) == 134) && !(WIFSIGNALED(st) && WTERMSIG(st) == SIGABRT)) return 6;
  }
  return 0;
}
