/* ci-run verdict: exit 0. ITIMER_REAL is a process's own: a vfork child's alarm arms the child, not its parent, and an execve keeps it, so the
   program the child starts ends by SIGALRM though it never set one (timeout(1)'s way); a child without one starts with none, its parent's
   still running. crt armed the parent, whom SIGALRM then ended, and the child waited for good (crt-dirfd-1225). */
#define _GNU_SOURCE
#include <sched.h>
#include <signal.h>
#include <stdio.h>
#include <sys/time.h>
#include <sys/wait.h>
#include <unistd.h>
extern char **environ;
static volatile int rang;
static void h(int s) { rang++; }
static char *carg;
static int csecs;
static char stack[65536];
static int child(void *x) {
  char *av[] = {"self", carg, 0};
  if (csecs) alarm(csecs);
  execve("/proc/self/exe", av, environ);
  _exit(99);
}
static int run(char *arg, int secs) { /* a vfork child, as ci makes one (clone's CLONE_VM | CLONE_VFORK) */
  int st = -1;
  carg = arg, csecs = secs;
  pid_t p = clone(child, stack + sizeof stack, CLONE_VM | CLONE_VFORK | SIGCHLD, 0);
  while (waitpid(p, &st, 0) != p) ;
  return st;
}
int main(int argc, char **argv) {
  struct itimerval it, two = {{0, 0}, {60, 0}};
  if (argc > 1) {
    if (getitimer(ITIMER_REAL, &it)) return 90;
    if (argv[1][0] == 'n') return it.it_value.tv_sec || it.it_value.tv_usec ? 91 : 5;
    if (!it.it_value.tv_sec && !it.it_value.tv_usec) return 92;
    pause();
    return 93;
  }
  signal(SIGALRM, h);
  int st = run("p", 1);
  if (WIFSIGNALED(st) ? WTERMSIG(st) != SIGALRM : WEXITSTATUS(st) != 128 + SIGALRM) return printf("status %x\n", st), 1; /* ci's child without --signals: its status */
  if (rang) return 2;
  setitimer(ITIMER_REAL, &two, 0);
  st = run("n", 0);
  if (!WIFEXITED(st) || WEXITSTATUS(st) != 5) return printf("status %x\n", st), 3;
  if (getitimer(ITIMER_REAL, &it) || it.it_value.tv_sec < 50) return 4;
  return 0;
}
