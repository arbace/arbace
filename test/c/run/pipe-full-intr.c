/* ci-run verdict: exit 0. A write that waits on a full pipe is ended by a signal whose handler has no SA_RESTART: EINTR when it moved
   nothing, its count when it moved some, as Linux's pipe_write answers: after O_NONBLOCK was set and cleared (fcntl), after a child
   started with the pipe's end (posix_spawn), and a write that moved 100 bytes first. crt made Go's host file blocking
   for good at the flag's clearing and at each child's start (Fd), and its host write then waited in the kernel, where no signal of
   the program's reached it: each step waited for good (crt-dir-share-1225's second part). Prints the steps that fail; its status is
   their number. */
#define _GNU_SOURCE
#include <errno.h>
#include <fcntl.h>
#include <signal.h>
#include <spawn.h>
#include <stdio.h>
#include <string.h>
#include <sys/time.h>
#include <sys/wait.h>
#include <unistd.h>
extern char **environ;
static int bad, alarms;
static char b[65536];
static void ck(int n, int ok) { if (!ok) printf("step %d: errno %d\n", n, errno), fflush(stdout), bad++; errno = 0; }
static void on(int s) { (void)s; alarms++; }
static void arm(void) { struct itimerval t = {{0, 0}, {0, 50000}}; setitimer(ITIMER_REAL, &t, 0); }
/* fill: n bytes into the empty pipe, which a blocking write takes whole (64 KiB the pipe holds) */
static int fill(int w, int n) { return write(w, b, n) == n; }
static void drain(int r) { int f = fcntl(r, F_GETFL); fcntl(r, F_SETFL, f | O_NONBLOCK); while (read(r, b, sizeof b) > 0) ; fcntl(r, F_SETFL, f); }
static int child(char *self) {
  pid_t c; int s;
  char *a[] = {self, "child", 0};
  return !posix_spawn(&c, self, 0, 0, a, environ) && waitpid(c, &s, 0) == c && s == 0;
}
int main(int argc, char **argv) {
  if (argc > 1) return 0;
  int p[2];
  struct sigaction sa;
  memset(&sa, 0, sizeof sa), sa.sa_handler = on, sigaction(SIGALRM, &sa, 0);
  ck(1, !pipe(p) && fcntl(p[0], F_GETPIPE_SZ) == 65536);
  /* O_NONBLOCK set and cleared: the full pipe's write EINTR */
  ck(2, !fcntl(p[1], F_SETFL, O_NONBLOCK) && !fcntl(p[1], F_SETFL, 0) && fill(p[1], 65536));
  arm(), ck(3, write(p[1], b, 1) == -1 && errno == EINTR && alarms == 1);
  /* a child started that has the pipe's end: the same */
  drain(p[0]), ck(4, child(argv[0]) && fill(p[1], 65536));
  arm(), ck(5, write(p[1], b, 4096) == -1 && errno == EINTR && alarms == 2);
  /* room for 100 bytes: a write of 4196 moves them, then waits, and the signal ends it with its count */
  drain(p[0]), ck(6, fill(p[1], 65436));
  arm(), ck(7, write(p[1], b, 4196) == 100 && alarms == 3);
  return bad;
}
