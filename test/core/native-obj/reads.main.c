/* Our own writing. */
#include <stdio.h>
long twice(long *, long *, long), glance(long *), wait(long *, long *, long), watch(long *, long), local(long), passing(long *, long *, long); void touch(long *);
static long word[2]; long level(long by) { return word[0] += by; }
int main(void) {
  for (long v = 1; v < 5; v++) {
    word[0] = 7; long a = twice(word, word, v); word[0] = 2; long b = wait(word, word, v * 9); word[0] = 0; long c = watch(word, v * 3); touch(word);
    long d = glance(word), e = local(v); word[0] = 40 + v; long f = passing(word, word, v); printf("%ld %ld %ld %ld %ld %ld\n", a, b, c, d, e, f);
  }
  return 0;
}
