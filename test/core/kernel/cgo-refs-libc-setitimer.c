// cgo's reference rungs (doc/core/SPEC.md §15.7.2), from the review of refs-go-1222: a program's own setitimer, which musl's alarm calls by its name with its own locals' addresses (SPEC 15.7.1's
// Limits: a raiser that links musl must pass musl's names as :reserved?)
#include <stdio.h>
#include <sys/time.h>
#include <unistd.h>
static int calls;
int setitimer(int which, const struct itimerval *restrict nv, struct itimerval *restrict old) {
  calls += 1 + (int)nv->it_value.tv_sec + which;
  if (old) { old->it_value.tv_sec = 4; old->it_value.tv_usec = 0; old->it_interval.tv_sec = 0; old->it_interval.tv_usec = 0; }
  return 0;
}
int main(void) {
  struct itimerval a = {{0, 0}, {2, 0}}, o = {{0, 0}, {0, 0}};
  setitimer(ITIMER_REAL, &a, &o);
  setitimer(ITIMER_REAL, &a, NULL);
  printf("calls %d old %ld\n", calls, (long)o.it_value.tv_sec);
  unsigned left = alarm(3);
  printf("calls %d left %u\n", calls, left);
  return 0;
}
