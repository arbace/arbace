/* ci-run verdict: exit 0. waitpid(-1) with two children, one of 1 s and one that ends at once, spawned in either order: Linux's
   do_wait gives whichever ends first, the quick one each time. crt's wait4(-1) picked one child of its map and waited for it
   alone (the reading of crt-signals-1223: wait-any.c, gcc 15.2 "round 0: quick first, round 1: quick first"). Checks itself. */
#define _GNU_SOURCE
#include <spawn.h>
#include <stdio.h>
#include <sys/wait.h>
#include <unistd.h>
extern char **environ;
static int bad;
static void want(const char *what, long long got, long long exp) {
  if (got != exp) { printf("BAD %s: %lld, want %lld\n", what, got, exp); bad = 1; } else printf("%s: %lld\n", what, got);
}
int main(void) {
  int round;
  for (round = 0; round < 2; round++) {
    char *slow[] = {"sleep", "1", 0}, *quick[] = {"true", 0};
    pid_t a, b, q, s, r;
    int st = -1;
    if (round == 0) { posix_spawn(&a, "/bin/sleep", 0, 0, slow, environ); posix_spawn(&b, "/bin/true", 0, 0, quick, environ); q = b; s = a; }
    else { posix_spawn(&a, "/bin/true", 0, 0, quick, environ); posix_spawn(&b, "/bin/sleep", 0, 0, slow, environ); q = a; s = b; }
    r = waitpid(-1, &st, 0);
    printf("round %d: ", round);
    want("the quick child first", r == q, 1);
    want("  its status 0", st, 0);
    want("  then the slow one", waitpid(-1, &st, 0) == s, 1);
    want("  no child left: ECHILD", waitpid(-1, &st, 0), -1);
  }
  return bad;
}
