// cgo's reference rungs (doc/core/SPEC.md §15.7.2), from the review of refs-go-1222: a program's own nanosleep, which musl's sleep calls by its name (SPEC 15.7.1's Limits: a raiser that links musl
// must pass musl's names as :reserved?)
#include <stdio.h>
#include <time.h>
#include <unistd.h>
static int calls;
int nanosleep(const struct timespec *req, struct timespec *rem) {
  calls += (int)req->tv_sec + 1;
  if (rem) { rem->tv_sec = 0; rem->tv_nsec = 0; }
  return 0;
}
int main(void) {
  struct timespec t = {2, 0}, r = {5, 5};
  nanosleep(&t, NULL);
  nanosleep(&t, &r);
  printf("calls %d rem %ld\n", calls, (long)r.tv_sec);
  unsigned left = sleep(3);
  printf("calls %d left %u\n", calls, left);
  return 0;
}
