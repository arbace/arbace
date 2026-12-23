/* ci-run verdict: exit 0. Two children that have both ended before the parent's first waitpid(-1): Linux's do_wait walks the
   parent's children in the order they were made (copy_process adds each at the tail), so the elder is reaped first, every time.
   Eight rounds, each spawning /bin/true (exit 0) and /bin/false (exit 1) in turn first, waiting 0.2 s, then reaping. crt took
   them in Go's map order, at random (the reading of crt-signals-1223's wait-any cure, E2). Checks itself. */
#define _GNU_SOURCE
#include <spawn.h>
#include <stdio.h>
#include <sys/wait.h>
#include <time.h>
#include <unistd.h>
extern char **environ;
int main(void) {
  int round, bad = 0;
  for (round = 0; round < 8; round++) {
    char *t[] = {"true", 0}, *f[] = {"false", 0};
    pid_t a, b, r1, r2;
    int st = -1;
    struct timespec d = {0, 200000000};
    if (round % 2 == 0) { posix_spawn(&a, "/bin/true", 0, 0, t, environ); posix_spawn(&b, "/bin/false", 0, 0, f, environ); }
    else { posix_spawn(&a, "/bin/false", 0, 0, f, environ); posix_spawn(&b, "/bin/true", 0, 0, t, environ); }
    nanosleep(&d, 0);
    r1 = waitpid(-1, &st, 0);
    r2 = waitpid(-1, &st, 0);
    printf("round %d: %s first\n", round, r1 == a ? "the elder" : r1 == b ? "the younger" : "neither");
    if (r1 != a || r2 != b) bad = 1;
  }
  return bad;
}
