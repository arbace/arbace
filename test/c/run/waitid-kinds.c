/* ci-run verdict: exit 0. waitid: the child's siginfo, WNOWAIT that leaves it, WNOHANG's zeros, any child and a group's, the wrong
   arguments in Linux's order. crt had none, ENOSYS (crt-diff-1224's seed 6). Checks itself. */
#define _GNU_SOURCE
#include <errno.h>
#include <signal.h>
#include <spawn.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>
#define CK(x) do { if (!(x)) return printf("line %d: %s (errno %d)\n", __LINE__, #x, errno), 1; } while (0)
#define NO(e, x) do { errno = 0; CK((x) == -1 && errno == (e)); } while (0)
extern char **environ;
static char *self;
static pid_t made(const char *what) {
  char *a[] = {self, (char *)what, 0};
  pid_t p;
  return posix_spawn(&p, self, 0, 0, a, environ) ? -1 : p;
}
int main(int argc, char **argv) {
  siginfo_t i;
  int s, p[2];
  char c;
  pid_t a, b;
  self = argv[0];
  if (argc > 1) {
    if (*argv[1] == 'w') return read(0, &c, 1) == 1 ? 9 : 8;
    return atoi(argv[1]);
  }
  NO(ECHILD, waitid(P_ALL, 0, &i, WEXITED));
  memset(&i, 1, sizeof i);
  NO(ECHILD, waitid(P_PID, 1, &i, WEXITED | WNOHANG));
  CK(i.si_signo == 0 && i.si_pid == 0); /* Linux clears it for an error too */
  NO(EINVAL, waitid(P_ALL, 0, &i, 0));
  NO(EINVAL, waitid(P_ALL, 0, &i, WNOHANG));
  NO(EINVAL, waitid(P_ALL, 0, &i, WEXITED | 0x100));
  NO(EINVAL, waitid(9, 0, &i, WEXITED));
  NO(EINVAL, waitid(P_PID, 0, &i, WEXITED));
  NO(EINVAL, waitid(P_PID, -3, &i, WEXITED));
  NO(EINVAL, waitid(P_PGID, -3, &i, WEXITED));
  NO(EBADF, waitid(P_PIDFD, 99, &i, WEXITED));
  for (int k = 0; k < 3; k++) { /* and for its arguments' */
    memset(&i, 1, sizeof i);
    CK(waitid(k ? P_PID : P_ALL, 0, &i, k == 2 ? WEXITED : 0) == -1 && errno == EINVAL && i.si_signo == 0 && i.si_pid == 0 && i.si_status == 0);
  }
  /* the end left, seen again, taken once */
  CK((a = made("7")) > 0);
  for (int k = 0; k < 2; k++) {
    memset(&i, 1, sizeof i);
    CK(waitid(P_PID, a, &i, WEXITED | WNOWAIT) == 0);
    CK(i.si_signo == SIGCHLD && i.si_code == CLD_EXITED && i.si_status == 7 && i.si_pid == a && i.si_uid == getuid() && i.si_errno == 0);
  }
  CK(waitid(P_ALL, 0, &i, WEXITED) == 0 && i.si_pid == a && i.si_status == 7);
  NO(ECHILD, waitid(P_PID, a, &i, WEXITED));
  CK((a = made("5")) > 0 && waitid(P_PGID, 0, &i, WEXITED | WNOWAIT) == 0 && i.si_pid == a);
  CK(waitpid(a, &s, 0) == a && WIFEXITED(s) && WEXITSTATUS(s) == 5);
  /* one that runs: zeros, then its end by a signal */
  CK(pipe(p) == 0 && dup2(p[0], 0) == 0 && (a = made("w")) > 0 && (b = made("w")) > 0);
  memset(&i, 1, sizeof i);
  CK(waitid(P_ALL, 0, &i, WEXITED | WNOHANG) == 0 && i.si_signo == 0 && i.si_pid == 0 && i.si_status == 0);
  CK(waitid(P_PID, a, 0, WEXITED | WNOHANG | WNOWAIT) == 0);
  CK(kill(a, SIGKILL) == 0 && waitid(P_PID, a, &i, WEXITED) == 0 && i.si_code == CLD_KILLED && i.si_status == SIGKILL && i.si_pid == a);
  CK(write(p[1], "x", 1) == 1 && waitid(P_PID, b, &i, WEXITED | WNOWAIT) == 0 && i.si_code == CLD_EXITED && i.si_status == 9);
  CK(waitid(P_ALL, 0, 0, WEXITED) == 0);
  NO(ECHILD, wait(0));
  return 0;
}
