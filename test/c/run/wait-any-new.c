/* ci-run verdict: exit 0. A thread waits for any child while one runs long, and another thread makes a new one, which ends first: a vfork
   child that exits, then a program. The waiting thread gets each at once. Before crt-wait-1224 ci's wait looked at the children there were
   when it began, and lasted to the long one's end. Then, with no other child, a vfork child still runs while the other thread waits: WNOHANG
   is 0, for any and for its id, and a wait without it gets the child at its end (crt-wait-2-1224: ECHILD). Checks itself. */
#define _GNU_SOURCE
#include <errno.h>
#include <pthread.h>
#include <sched.h>
#include <signal.h>
#include <spawn.h>
#include <stdio.h>
#include <sys/wait.h>
#include <unistd.h>
extern char **environ;
static char stack[65536] __attribute__((aligned(16)));
static int bad, st;

static void is(const char *what, int got, int want) {
  if (got != want) printf("%s: %d, not %d\n", what, got, want), bad = 1;
}
static void *any(void *a) { return (void *)(long)waitpid(-1, &st, 0); }
static int child(void *a) { _exit(3); }
static volatile int kid;
static int slowly(void *a) { kid = getpid(), usleep(200000), _exit(5); }
static void *during(void *a) {
  while (!kid) usleep(1000);
  int k = kid, w = a ? k : -1;
  is("WNOHANG, any", waitpid(-1, &st, WNOHANG), 0), is("WNOHANG, its id", waitpid(k, &st, WNOHANG), 0);
  errno = 0, is("no such child", waitpid(k + 1, &st, WNOHANG), -1), is("ECHILD", errno, ECHILD);
  is("the running child", waitpid(w, &st, 0), k), is("how it ended", WEXITSTATUS(st), 5);
  return 0;
}

int main(void) {
  char *slow[] = {"sleep", "20", 0}, *quick[] = {"sh", "-c", "exit 4", 0};
  int first, r;
  pthread_t t;
  void *v;
  if (posix_spawnp(&first, "sleep", 0, 0, slow, environ)) return 2;
  for (int i = 0; i < 2; i++) {
    pthread_create(&t, 0, any, 0), usleep(50000);
    if (!i) r = clone(child, stack + sizeof stack, CLONE_VM | CLONE_VFORK | SIGCHLD, 0);
    else if (posix_spawnp(&r, "sh", 0, 0, quick, environ)) return 2;
    pthread_join(t, &v);
    is(i ? "the program" : "the vfork child", (long)v, r), is("its status", WEXITSTATUS(st), 3 + i);
  }
  kill(first, SIGKILL), is("the first", waitpid(first, &st, 0), first), is("killed", WTERMSIG(st), SIGKILL);
  for (long i = 0; i < 2; i++) {
    kid = 0, pthread_create(&t, 0, during, (void *)i);
    r = clone(slowly, stack + sizeof stack, CLONE_VM | CLONE_VFORK | SIGCHLD, 0), pthread_join(t, 0);
    is("no child left", waitpid(-1, &st, 0), -1), is("its id", r, kid);
  }
  return bad;
}
