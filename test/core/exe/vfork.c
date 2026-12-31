/* vfork's child runs in its parent's memory (doc/core/BACKEND-PILOT.md §29.2, P89): a line a part, vfork.out gcc 15.2.0's output. Programs
   count on it to learn why an exec failed; the parent goes on with its own frame, whatever the child called meanwhile. */
#define _GNU_SOURCE
#include <errno.h>
#include <fenv.h>
#include <stdio.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

static char *self;
static volatile int steps;
static int deep(int n) {
  volatile int pad[40];
  for (int i = 0; i < 40; i++) pad[i] = n * i - 3;
  return n ? deep(n - 1) + pad[5] : pad[39];
}
static void leave(int n, char **a) { volatile long w[9]; for (int i = 0; i < 9; i++) w[i] = ~n; if (n) leave(n - 1, a); else execv(a[0], a); steps += (int)w[n % 9] * 0; }
static int ended(pid_t p) { int s = -1; while (waitpid(p, &s, 0) < 0 && errno == EINTR); return s; }
/* why: errno of an exec that failed, 0 of one that did not */
static int start(char *file, int at, int *why) {
  char *a[] = { file, "child", 0 }; volatile int failed = 0; int before[6];
  for (int i = 0; i < 6; i++) before[i] = at + i;
  pid_t p = vfork();
  if (p == 0) { steps++; leave(at, a); failed = errno; _exit(111); }
  int s = ended(p), sum = 0;
  for (int i = 0; i < 6; i++) sum += before[i] - at;
  *why = p > 0 ? failed : -1;
  return sum == 15 ? s : -2;
}
static long weigh(long a, double d) {
  pid_t p; int s;
  long r = deep((int)a) * 1000L + ((p = vfork()) == 0 ? (deep(20), _exit(5), 0L) : 1L);
  s = ended(p);
  return r + s + (long)(d * 8);
}
int main(int argc, char **argv) {
  int why, s, sum = 0;
  if (argc > 1) return 23;
  self = "/proc/self/exe";
  s = start("/no/such/file", 0, &why); printf("told %d %d %d\n", s, why == ENOENT, steps);
  s = start("/", 12, &why); printf("deep %d %d %d\n", s, why == EACCES, steps);
  s = start(self, 25, &why); printf("run %d %d %d\n", s, why, steps);
  printf("kept %ld\n", weigh(7, 2.5));
  pid_t p = vfork();
  if (p == 0) { fesetround(FE_UPWARD); feraiseexcept(FE_OVERFLOW); deep(3); _exit(6); }
  printf("float %d %d %d\n", ended(p), fegetround() == FE_TONEAREST, fetestexcept(FE_OVERFLOW));
  for (int i = 0; i < 200; i++) sum += start(i % 3 ? self : "/no", i % 40, &why) + why;
  printf("many %d %d\n", sum, steps);
  return 34;
}
