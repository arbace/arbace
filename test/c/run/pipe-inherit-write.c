/* ci-run verdict: exit 0. A child that inherits the write end of a pipe, blocking, with ITIMER_REAL armed and far away, writes 200,000
   bytes into it while the reader sleeps: the write waits for room and moves them all, as Linux's pipe_write. crt's write by RWF_NOWAIT
   (crt-dir-share-1225) waited on Go's poller, which does not hold a descriptor inherited blocking (os.NewFile): the child's write gave
   65536 (main's reading of 89588499d7); the rest is now written as before. gcc 15.2 gives 0 at -O0 and -O2 (main's host). Prints the
   steps that fail; its status is their number. */
#define _GNU_SOURCE
#include <errno.h>
#include <spawn.h>
#include <stdio.h>
#include <string.h>
#include <sys/time.h>
#include <sys/wait.h>
#include <unistd.h>
extern char **environ;
static char b[200000];
int main(int argc, char **argv) {
  if (argc > 1) {
    struct itimerval t = {{0, 0}, {30, 0}};
    setitimer(ITIMER_REAL, &t, 0);
    long n = write(5, b, sizeof b);
    if (n != sizeof b) { printf("child: write %ld errno %d\n", n, errno); fflush(stdout); return 1; }
    n = write(5, b, sizeof b);
    if (n != sizeof b) { printf("child: second write %ld errno %d\n", n, errno); fflush(stdout); return 2; }
    return 0;
  }
  int p[2], s, bad = 0;
  if (pipe(p)) return 9;
  dup2(p[1], 5);
  if (p[1] != 5) close(p[1]);
  pid_t c;
  char *a[] = {argv[0], "child", 0};
  if (posix_spawn(&c, argv[0], 0, 0, a, environ)) return 8;
  close(5);
  usleep(300000);
  long all = 0, n;
  static char r[4096];
  while ((n = read(p[0], r, sizeof r)) > 0) all += n;
  if (all != 400000) printf("step 1: read %ld\n", all), bad++;
  if (waitpid(c, &s, 0) != c || s) printf("step 2: status %d\n", s), bad++;
  return bad;
}
