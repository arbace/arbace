/* ci-run verdict: exit 0. What crt cannot do of these calls it refuses with EOPNOTSUPP, which Linux gives none of them, and never
   answers 0 for: a limit it would not enforce (the processor time, a file's size, the data's, a stack below crt's, the address space's),
   MADV_DONTNEED of static data and MADV_REMOVE, a sleep on the processor time's clock (doc/c/SPEC.md §12.1); a hard limit
   raised is EPERM, Linux's answer to one who is not root. Linux
   does each of them (there the sleep never ends), so this row is Arbace's own, not gcc's; crt answered 0 to all. Checks itself. */
#define _GNU_SOURCE
#include <errno.h>
#include <stdio.h>
#include <sys/mman.h>
#include <sys/resource.h>
#include <time.h>
static int bad;
static void want(const char *what, int got, int exp) {
  if (got != exp) { printf("BAD %s: %d, want %d\n", what, got, exp); bad = 1; } else printf("%s: %d\n", what, got);
}
static _Alignas(4096) char page[4096] = {7};
int main(void) {
  int res[] = {RLIMIT_CPU, RLIMIT_FSIZE, RLIMIT_DATA, RLIMIT_STACK, RLIMIT_AS};
  for (int i = 0; i < 5; i++) {
    struct rlimit r, n = {1 << 20, 1 << 30};
    errno = 0;
    want("the limit", setrlimit(res[i], &n) == -1 && errno == EOPNOTSUPP, 1);
    getrlimit(res[i], &r);
    want("is not shown", r.rlim_cur != 1 << 20, 1);
  }
  struct rlimit low = {0, 1000}, up = {0, 1001}, r;
  want("a hard limit lowered", setrlimit(RLIMIT_CORE, &low), 0);
  errno = 0;
  want("and raised", setrlimit(RLIMIT_CORE, &up) == -1 && errno == EPERM, 1);
  getrlimit(RLIMIT_CORE, &r);
  want("stays", r.rlim_max, 1000);
  errno = 0;
  want("static data", madvise(page, 4096, MADV_DONTNEED) == -1 && errno == EOPNOTSUPP, 1);
  want("keeps its bytes", page[0], 7);
  errno = 0;
  want("MADV_REMOVE", madvise(page, 4096, MADV_REMOVE) == -1 && errno == EOPNOTSUPP, 1);
  struct timespec t = {0, 1};
  want("a sleep on the processor time", clock_nanosleep(CLOCK_PROCESS_CPUTIME_ID, 0, &t, 0), EOPNOTSUPP);
  return bad;
}
