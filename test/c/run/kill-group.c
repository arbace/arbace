/* ci-run verdict: exit 0. A signal for a process group: kill(0), and kill of the program's own group, reach the program and its child, and kill
   of a child's own group that child alone; a signal Linux has not is EINVAL. The signal is SIGURG, which a process without a handler
   ignores, so whoever else is in the group hears nothing. Before crt-silent-1224 ci's kill(0) was for the program alone, and any other
   group ESRCH. gcc 15.2 passes it on x86-64 Linux 7.3.9 (2026-12-24). Checks itself. */
#define _GNU_SOURCE
#include <errno.h>
#include <signal.h>
#include <spawn.h>
#include <stdio.h>
#include <sys/wait.h>
#include <unistd.h>
extern char **environ;
static int bad;
static volatile int heard;
#define CK(x) ((x) ? (void)0 : (void)(printf("line %d: %s (errno %d)\n", __LINE__, #x, errno), bad++))
static void on(int s) { heard++; }

static int start(char *exe, char **a) {
  posix_spawn_file_actions_t f;
  int p, r[2];
  char c;
  pipe(r), posix_spawn_file_actions_init(&f), posix_spawn_file_actions_adddup2(&f, r[1], 2);
  CK(!posix_spawnp(&p, exe, &f, 0, a, environ)), close(r[1]), CK(read(r[0], &c, 1) == 1), close(r[0]);
  return p;
}

int main(void) {
  char *near[] = {"sh", "-c", "trap 'exit 7' URG; echo >&2; for i in $(seq 200); do sleep 0.05; done", 0}, *apart[] = {"setsid", "sh", "-c", "echo >&2; exec sleep 20", 0};
  int s, p, q;
  signal(SIGURG, on), CK(getpgrp() > 0 && getpgid(getpid()) == getpgrp());
  for (int i = 0; i < 2; i++) {
    p = start("sh", near), heard = 0, errno = 0;
    CK(kill(0, 65) == -1 && errno == EINVAL), CK(!kill(0, 0)), CK(!heard), CK(getpgid(p) == getpgrp());
    CK(!kill(i ? -getpgrp() : 0, SIGURG)), CK(heard == 1), CK(waitpid(p, &s, 0) == p && WIFEXITED(s) && WEXITSTATUS(s) == 7);
  }
  q = start("setsid", apart), CK(getpgid(q) == q), CK(!kill(0, SIGURG)), heard = 0;
  errno = 0, CK(waitpid(0, &s, WNOHANG) == -1 && errno == ECHILD), CK(!kill(-q, SIGTERM));
  CK(waitpid(-q, &s, 0) == q && WIFSIGNALED(s) && WTERMSIG(s) == SIGTERM), CK(!heard);
  /* a wait that a signal ended, then the child's end: a zombie still, its number told nothing */
  struct sigaction a = {.sa_handler = on};
  sigaction(SIGALRM, &a, 0), p = start("sh", near), ualarm(100000, 0), errno = 0, CK(waitpid(p, &s, 0) == -1 && errno == EINTR), CK(!kill(p, SIGURG));
  usleep(400000), CK(!kill(p, 0)), CK(!kill(p, SIGTERM)), CK(getpgid(p) == getpgrp()), CK(waitpid(0, &s, 0) == p && WIFEXITED(s) && WEXITSTATUS(s) == 7);
  errno = 0, CK(kill(-2147483647, 65) == -1 && errno == ESRCH);
  return bad != 0;
}
