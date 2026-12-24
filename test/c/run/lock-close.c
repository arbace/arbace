/* ci-run verdict: exit 0. crt-lock-close-1224: a process's record locks on a file end when it closes any descriptor of that file (fcntl(2)),
   a dup's too, which shares its host descriptor in crt: the host saw no close and kept the lock. Seen from outside the program, in /proc/locks.
   A child's closes, of its file actions and at its end, are another process's and leave it. An open file description's own lock (flock) stays. Checks itself. */
#define _GNU_SOURCE
#include <errno.h>
#include <fcntl.h>
#include <spawn.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/file.h>
#include <sys/stat.h>
#include <sys/syscall.h>
#include <sys/wait.h>
#include <unistd.h>
static int bad;
#define IS(x, y) do { long long x_ = (x); if (x_ != (y)) { printf("%d: %s: %lld, errno %d\n", __LINE__, #x, x_, errno); bad++; } } while (0)
/* the locks of a kind the host has on fd's file */
static int held(int fd, const char *kind) {
  struct stat s; char key[64], line[256]; int n = 0;
  if (fstat(fd, &s)) return -1;
  snprintf(key, sizeof key, ":%llu ", (unsigned long long)s.st_ino);
  FILE *f = fopen("/proc/locks", "r"); if (!f) return -2;
  while (fgets(line, sizeof line, f)) n += strstr(line, key) && strstr(line, kind);
  fclose(f); return n;
}
static int lock(int fd, short type) { struct flock l = {.l_type = type, .l_whence = SEEK_SET, .l_start = 0, .l_len = 10}; return fcntl(fd, F_SETLK, &l); }
/* a program started with file actions on the locked descriptor and a dup of it */
static int start(int closed, int dupped) {
  extern char **environ; char *argv[] = {"sh", "-c", ":", 0}; pid_t pid; int st = -1; posix_spawn_file_actions_t a;
  posix_spawn_file_actions_init(&a);
  if (closed >= 0) posix_spawn_file_actions_addclose(&a, closed);
  if (dupped >= 0) { posix_spawn_file_actions_adddup2(&a, dupped, 90); posix_spawn_file_actions_adddup2(&a, 0, 90); }
  if (posix_spawn(&pid, "/bin/sh", &a, 0, argv, environ) || waitpid(pid, &st, 0) != pid) return -1;
  posix_spawn_file_actions_destroy(&a); return st;
}
int main(void) {
  const char *name = "lock-close.tmp";
  int a = open(name, O_RDWR | O_CREAT | O_TRUNC, 0600), other = open("lock-other.tmp", O_RDWR | O_CREAT | O_TRUNC, 0600), b, c;
  IS(a >= 0 && other >= 0, 1); IS(held(a, "POSIX"), 0);
  IS(lock(a, F_WRLCK), 0); IS(held(a, "POSIX"), 1);
  /* close of a dup, of the first of two, by dup2 over it, by close_range */
  b = dup(a); IS(held(a, "POSIX"), 1); IS(close(b), 0); IS(held(a, "POSIX"), 0);
  IS(lock(a, F_WRLCK), 0); b = dup(a); IS(close(a), 0); IS(held(b, "POSIX"), 0); a = b;
  IS(lock(a, F_RDLCK), 0); b = fcntl(a, F_DUPFD, 50); IS(held(a, "POSIX"), 1); IS(dup2(other, b), b); IS(held(a, "POSIX"), 0); close(b);
  IS(lock(a, F_WRLCK), 0); b = dup2(a, 60); IS(syscall(SYS_close_range, 60, 70, 0), 0); IS(held(a, "POSIX"), 0);
  /* of another description of the file, and of its dup */
  IS(lock(a, F_WRLCK), 0); b = open(name, O_RDONLY); c = dup(b); IS(held(a, "POSIX"), 1); IS(close(c), 0); IS(held(a, "POSIX"), 0);
  IS(lock(a, F_WRLCK), 0); IS(close(b), 0); IS(held(a, "POSIX"), 0);
  /* another file's close leaves it; the descriptor stays usable */
  IS(lock(a, F_WRLCK), 0); b = dup(other); IS(close(b), 0); IS(held(a, "POSIX"), 1); IS(write(a, "x", 1), 1); IS(lock(a, F_UNLCK), 0); IS(held(a, "POSIX"), 0);
  /* children */
  IS(lock(a, F_WRLCK), 0); IS(start(-1, -1), 0); IS(held(a, "POSIX"), 1); b = dup(a); IS(start(b, -1), 0); IS(held(a, "POSIX"), 1);
  IS(start(a, b), 0); IS(held(a, "POSIX"), 1); IS(system(":"), 0); IS(held(a, "POSIX"), 1);
  FILE *p = popen(":", "r"); IS(p != 0 && pclose(p) == 0, 1); IS(held(a, "POSIX"), 1); IS(close(b), 0); IS(held(a, "POSIX"), 0);
  /* a description's own lock ends with its last descriptor */
  IS(flock(a, LOCK_EX), 0); b = dup(a); IS(close(b), 0); IS(held(a, "FLOCK"), 1); IS(flock(a, LOCK_UN), 0); IS(held(a, "FLOCK"), 0);
  close(a); close(other); unlink(name); unlink("lock-other.tmp");
  return bad != 0;
}
