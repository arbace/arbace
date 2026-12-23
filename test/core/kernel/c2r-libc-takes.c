/* A program's own definition of a function musl's members call (doc/core/SPEC.md §15.25): the linker gives musl's alarm, an archive
   member, the program's setitimer, as gcc -static and ci do (`7 1`); a private Rust item left it musl's (`0 0`). It is printed under its
   symbol. a64l is musl's too, but no member the program reaches uses it: private. Control libc-private. Arbace's own, EPL-1.0.
   c2r-run: equal */
#include <sys/time.h>
#include <unistd.h>
#include <stdio.h>

int calls;
int setitimer(int w, const struct itimerval *restrict n, struct itimerval *restrict o) {
  calls += 1 + w + (int) n->it_value.tv_sec;
  if (o) o->it_value.tv_sec = 7, o->it_value.tv_usec = 0;
  return 0;
}
long a64l(const char *s) { return s[0] * 2; }

int main(void) {
  unsigned r = alarm(3);
  printf("%u %d %ld\n", r, calls, a64l("a"));
  return 0;
}
