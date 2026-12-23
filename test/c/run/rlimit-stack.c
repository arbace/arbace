/* ci-run verdict: exit 0. The stack's soft limit raised to the hard one, a program's common first step before a deep recursion: 0, and
   the limit shown. Under ci it is shown and binds nothing: ci's own bound of calls ends a run (doc/c/SPEC.md §12). crt-silent-1223
   refused it (EOPNOTSUPP); before that ci answered 0 and showed the old limit. Checks itself. */
#include <stdio.h>
#include <sys/resource.h>

static int deep(int n) { volatile char b[100]; b[n % 100] = 1; return n ? deep(n - 1) + b[n % 100] : 0; }

int main(void) {
  struct rlimit r, s;
  if (getrlimit(RLIMIT_STACK, &r)) return 1;
  r.rlim_cur = r.rlim_max;
  if (setrlimit(RLIMIT_STACK, &r)) return perror("setrlimit"), 2;
  if (getrlimit(RLIMIT_STACK, &s)) return 3;
  if (s.rlim_cur != r.rlim_max || s.rlim_max != r.rlim_max) return 4;
  return deep(1000) == 1000 ? 0 : 5;
}
