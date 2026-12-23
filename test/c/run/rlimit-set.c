/* ci-run verdict: exit 0. setrlimit's limit is the one getrlimit then shows, prlimit gives the old one while it sets the new, and
   a soft limit above the hard one is EINVAL; RLIMIT_NOFILE's binds dup, open, pipe, F_DUPFD and dup2. crt answered 0 and dropped
   the new limit. Checks itself. */
#define _GNU_SOURCE
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <sys/resource.h>
#include <unistd.h>
static int bad;
static void want(const char *what, long long got, long long exp) {
  if (got != exp) { printf("BAD %s: %lld, want %lld\n", what, got, exp); bad = 1; } else printf("%s: %lld\n", what, got);
}
int main(void) {
  struct rlimit r, o, n = {4096, 65536};
  want("set the core size", setrlimit(RLIMIT_CORE, &n), 0);
  want("get", getrlimit(RLIMIT_CORE, &r), 0);
  want("its soft limit", r.rlim_cur, 4096);
  want("its hard limit", r.rlim_max, 65536);
  n.rlim_cur = 0;
  want("prlimit", prlimit(0, RLIMIT_CORE, &n, &o), 0);
  want("the old soft limit", o.rlim_cur, 4096);
  getrlimit(RLIMIT_CORE, &r);
  want("the new one", r.rlim_cur, 0);
  want("the hard one kept", r.rlim_max, 65536);
  n.rlim_cur = 65537;
  errno = 0;
  want("soft above hard", setrlimit(RLIMIT_CORE, &n) == -1 && errno == EINVAL, 1);
  getrlimit(RLIMIT_CORE, &r);
  want("changes nothing", r.rlim_cur, 0);
  errno = 0;
  want("an unknown resource", setrlimit(16, &n) == -1 && errno == EINVAL, 1);
  getrlimit(RLIMIT_NOFILE, &r);
  want("another resource is not touched", r.rlim_cur != 0, 1);
  getrlimit(RLIMIT_STACK, &r);
  want("the limit as it is", setrlimit(RLIMIT_STACK, &r), 0);
  r.rlim_max = r.rlim_cur + 4096;
  want("the stack's hard limit", setrlimit(RLIMIT_STACK, &r), 0);
  int a = dup(0), b = dup(0), p[2];
  close(b);
  getrlimit(RLIMIT_NOFILE, &o);
  r = o;
  r.rlim_cur = a + 1;
  want("no descriptor above it", setrlimit(RLIMIT_NOFILE, &r), 0);
#define FAILS(call, e) (errno = 0, (call) == -1 && errno == (e))
  want("dup", FAILS(dup(0), EMFILE), 1);
  want("open", FAILS(open("/", O_RDONLY), EMFILE), 1);
  want("pipe", FAILS(pipe(p), EMFILE), 1);
  want("F_DUPFD past it", FAILS(fcntl(0, F_DUPFD, a + 1), EINVAL), 1);
  want("dup2 past it", FAILS(dup2(0, a + 1), EBADF), 1);
  want("an open one still works", fcntl(a, F_GETFD), 0);
  r.rlim_cur = a + 2;
  setrlimit(RLIMIT_NOFILE, &r);
  want("room for one, a pipe needs two", FAILS(pipe(p), EMFILE), 1);
  want("the one is still free", dup(0), a + 1);
  close(a + 1);
  want("the old limit again", setrlimit(RLIMIT_NOFILE, &o), 0);
  want("a pipe", pipe(p), 0);
  want("another process, none", FAILS(prlimit(999999999, RLIMIT_CORE, 0, &r), ESRCH), 1);
  return bad;
}
