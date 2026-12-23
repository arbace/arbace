// The program's own definition of a name musl calls: alarm(3) is setitimer, sleep(3) nanosleep. What musl calls keeps the
// signature C gives it (SPEC.md §15.7.2). (c2r links the program's functions under Rust's names, so musl's own calls reach musl's,
// references or not: the program calls the two itself.)
// c2r-ref: setitimer.new - library-name
// c2r-ref: setitimer.old - library-name
// c2r-ref: nanosleep.req - library-name
#include <stdio.h>
#include <time.h>
#include <sys/time.h>
static int calls;
int setitimer(int which, const struct itimerval *restrict new, struct itimerval *restrict old) {
  calls += (int) new->it_value.tv_sec;
  old->it_value.tv_sec = 5; old->it_value.tv_usec = 0;
  return 0;
}
int nanosleep(const struct timespec *req, struct timespec *rem) { calls += 100 * (int) req->tv_sec; (void) rem; return 0; }
int main(void) {
  struct itimerval a = {{0, 0}, {2, 0}}, b;
  struct timespec t = {3, 0};
  setitimer(ITIMER_REAL, &a, &b);
  nanosleep(&t, 0);
  printf("%d\n", calls);
  return 0;
}
