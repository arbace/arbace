/* ci-run verdict: exit 0. clone(CLONE_VM | CLONE_VFORK) with a flag that shares or tells something more: it is done (Linux: the child's close,
   chdir and end are the parent's to see), or the program ends by name (ci: §12.1, a fault of signal 11), and never goes on without it. Each is
   tried by the program run again. Before crt-silent-1224 ci dropped the flags. gcc 15.2 passes it on x86-64 Linux 7.3.9 (2026-12-24).
   Checks itself. */
#define _GNU_SOURCE
#include <errno.h>
#include <fcntl.h>
#include <sched.h>
#include <signal.h>
#include <spawn.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>
extern char **environ;
static char stack[65536] __attribute__((aligned(16)));
static int fd, tid;
static int child(void *a) { close(fd), chdir("/proc"), _exit(3); }

/* 0: done as asked; 1: gone on without it */
static int tried(int k) {
  char was[4096], is[4096];
  int s, f[] = {CLONE_VM | CLONE_VFORK | SIGCHLD, CLONE_VM | CLONE_VFORK | CLONE_FILES | SIGCHLD, CLONE_VM | CLONE_VFORK | CLONE_FS | SIGCHLD,
                CLONE_VM | CLONE_VFORK, CLONE_VM | CLONE_VFORK | CLONE_PARENT_SETTID | SIGCHLD};
  fd = open("/dev/null", O_RDONLY), getcwd(was, sizeof was);
  int p = clone(child, stack + sizeof stack, f[k], 0, &tid);
  if (p < 0) return 1;
  int closed = fcntl(fd, F_GETFD) == -1, moved = !getcwd(is, sizeof is) || strcmp(is, was);
  int seen = waitpid(p, &s, 0) == p;
  return closed != (k == 1) || moved != (k == 2) || seen != (k != 3) || (k == 4 && tid != p);
}

int main(int n, char **v) {
  int bad = 0;
  if (n > 1) return tried(atoi(v[1]));
  for (int k = 0; k < 5; k++) {
    char a[2] = {'0' + k, 0}, *me[] = {v[0], a, 0};
    int s, p;
    if (posix_spawn(&p, v[0], 0, 0, me, environ) || waitpid(p, &s, 0) != p) return 9;
    int named = k && (WIFSIGNALED(s) ? WTERMSIG(s) == SIGSEGV : WEXITSTATUS(s) == 128 + SIGSEGV);
    if (!named && !(WIFEXITED(s) && WEXITSTATUS(s) == 0)) printf("flags %d: status %#x\n", k, s), bad = 1;
  }
  return bad;
}
