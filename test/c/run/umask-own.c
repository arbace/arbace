/* ci-run verdict: exit 0. The file mode mask is the process's own, as Linux keeps it: what the caller had at the start, changed by umask(2)
   alone, given to a child that execs, a clone's own from there on. Before its cure ci began with 022 whatever the caller had. Checks itself. */
#define _GNU_SOURCE
#include <fcntl.h>
#include <sched.h>
#include <signal.h>
#include <spawn.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <unistd.h>

extern char **environ;
static int bad;
static void want(const char *w, int got, int exp) {
  if (got != exp) printf("%s: %#o, not %#o\n", w, got, exp), bad = 1;
}
static int made(int perm) {
  char p[] = "umask-own.XXXXXX";
  snprintf(p, sizeof p, "umask-own.%d", getpid() % 100000);
  unlink(p);
  int fd = open(p, O_CREAT | O_EXCL | O_RDWR, perm);
  struct stat s;
  if (fd < 0 || fstat(fd, &s)) return -1;
  close(fd), unlink(p);
  return s.st_mode & 07777;
}
static int status_umask(void) {
  char l[200];
  int m = -1;
  FILE *f = fopen("/proc/self/status", "r");
  while (f && fgets(l, sizeof l, f)) sscanf(l, "Umask: %o", &m);
  if (f) fclose(f);
  return m;
}
static int spawned(const char *file, char **v) {
  pid_t p;
  int st;
  if (posix_spawn(&p, file, 0, 0, v, environ) || waitpid(p, &st, 0) != p) return -1;
  return WIFEXITED(st) ? WEXITSTATUS(st) : -2;
}
static char stack[65536] __attribute__((aligned(16)));
static int cloned(void *a) {
  int was = umask(077);
  _exit(was == 027 && made(0666) == 0600 ? 0 : 1);
}

int main(int c, char **v) {
  if (c > 1) { /* the program again, its caller's mask 027 */
    want("the second's file", made(0666), 0640);
    want("the second's mask at its start", umask(0), 027);
    want("its file under 0", made(0666), 0666);
    return bad;
  }
  int at = status_umask(), was = umask(027);
  want("the mask at the start", was, at);
  want("umask(2)'s answer", umask(027), 027);
  want("the kernel's word for it", status_umask(), 027);
  want("a file", made(0666), 0640);
  want("a file of every bit", made(0777), 0750);
  char *sh[] = {"sh", "-c", "[ $(umask) = 0027 ]", 0}, *me[] = {v[0], "again", 0};
  want("a shell's mask", spawned("/bin/sh", sh), 0);
  want("the program again", spawned(v[0], me), 0);
  int st;
  pid_t p = clone(cloned, stack + sizeof stack, CLONE_VM | CLONE_VFORK | SIGCHLD, 0);
  if (p < 0 || waitpid(p, &st, 0) != p) return 2;
  want("a clone's mask", st, 0);
  want("the parent's file after it", made(0666), 0640);
  want("the kernel's word after it", status_umask(), 027);
  want("the parent's after it", umask(027), 027);
  return bad;
}
