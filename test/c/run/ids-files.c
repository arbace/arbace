/* ci-run verdict: exit 0. The program's ids are those its files are made with, and a signal it sends itself names. Before
   c-silent-2-1223 ci said 0 whoever ran it, so the row fails there for any user but root (a run in a user namespace of its own:
   unshare -U). Checks itself. */
#define _GNU_SOURCE
#include <fcntl.h>
#include <signal.h>
#include <spawn.h>
#include <stdio.h>
#include <sys/stat.h>
#include <unistd.h>

static volatile long sent = -1;
static void on(int s, siginfo_t *i, void *u) { sent = i->si_uid; }

int main(void) {
  struct stat s;
  struct sigaction a = {.sa_sigaction = on, .sa_flags = SA_SIGINFO};
  int fd = open("ci-ids-files.tmp", O_RDWR | O_CREAT | O_EXCL, 0600);
  if (fd < 0 || unlink("ci-ids-files.tmp") || fstat(fd, &s)) return 1;
  if (s.st_uid != geteuid()) return printf("the file's user %d, geteuid %d\n", s.st_uid, geteuid()), 2;
  if (s.st_gid != getegid()) return printf("the file's group %d, getegid %d\n", s.st_gid, getegid()), 3;
  if (getuid() != geteuid() || getgid() != getegid()) return 4;
  sigaction(SIGUSR1, &a, 0);
  raise(SIGUSR1);
  if (sent != getuid()) return printf("si_uid %ld, getuid %d\n", sent, getuid()), 5;
  sigset_t chld, before;
  pid_t p;
  char *const v[] = {"sh", "-c", "exit 3", 0};
  sigaction(SIGCHLD, &a, 0);
  sigemptyset(&chld), sigaddset(&chld, SIGCHLD), sigprocmask(SIG_BLOCK, &chld, &before);
  sent = -1;
  if (posix_spawn(&p, "/bin/sh", 0, 0, v, 0)) return 6;
  /* the child's end: SIGCHLD's */
  while (sent < 0) sigsuspend(&before);
  if (sent != getuid()) return printf("the child's si_uid %ld, getuid %d\n", sent, getuid()), 7;
  return 0;
}
