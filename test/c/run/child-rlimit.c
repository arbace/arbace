/* ci-run verdict: exit 0. A child that shares the memory (clone with CLONE_VM and CLONE_VFORK, as posix_spawn's) has limits of its own: what
   it sets is not the parent's. Linux 7.3.9 so; by crt-silent-1223's review, before which ci left the child's limit in the parent.
   Checks itself. */
#define _GNU_SOURCE
#include <sched.h>
#include <signal.h>
#include <stdio.h>
#include <sys/resource.h>
#include <sys/wait.h>
#include <unistd.h>

static char stack[65536] __attribute__((aligned(16)));
static struct rlimit seen;

static int child(void *a) {
  struct rlimit n = {100, 200};
  if (setrlimit(RLIMIT_CORE, &n) || getrlimit(RLIMIT_CORE, &seen)) _exit(1);
  _exit(7);
}

int main(void) {
  struct rlimit r, o = {300, 400};
  int st;
  if (setrlimit(RLIMIT_CORE, &o)) return 1;
  pid_t p = clone(child, stack + sizeof stack, CLONE_VM | CLONE_VFORK | SIGCHLD, 0);
  if (p < 0 || waitpid(p, &st, 0) != p || !WIFEXITED(st) || WEXITSTATUS(st) != 7) return 2;
  if (seen.rlim_cur != 100 || seen.rlim_max != 200) return 3;
  if (getrlimit(RLIMIT_CORE, &r)) return 4;
  if (r.rlim_cur != 300 || r.rlim_max != 400) return printf("the parent's: %ld %ld\n", (long)r.rlim_cur, (long)r.rlim_max), 5;
  return 0;
}
