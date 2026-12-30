/* object-frame-literal.c's harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
#include <string.h>
struct van { short driver; void *shelf[28]; int road; char full; };
int parcel; static int posted;
int empty_van(void), van_of(short), sorted(int, int), sealed(void), rounds(int), loaded_again(int), kept_by(void *), closed(long), racks(int), shipped(short);
struct van given(void); long opened(int);
/* says each byte that holds something, an address of the parcel as the word it is; every other time what was handed in comes back spoiled */
int post(void *what, unsigned long bytes)
{
  unsigned char *at = what, *end = at + bytes; void *is = &parcel; int sum = 0;
  while (at < end) {
    if (end - at >= 8 && !memcmp(at, &is, 8)) { printf(" [%ld]", (long)(at - (unsigned char *)what)); at += 8; sum += 5; continue; }
    if (*at) { printf(" %ld=%d", (long)(at - (unsigned char *)what), *at); sum = sum * 3 + *at; }
    at++;
  }
  printf(" of %lu;", bytes); if (posted++ % 2) memset(what, 0xc3, bytes / 2);
  return sum % 997;
}
#define SAY(call) do { posted = 0; int said = call; printf(" %s: %d\n", #call, said); } while (0)
int main(void)
{
  SAY(sealed()); SAY(empty_van()); SAY(van_of(0)); SAY(van_of(-300)); SAY(rounds(3)); SAY(loaded_again(27));
  SAY(sorted(0, 0)); SAY(sorted(3, 0)); SAY(sorted(2, 1)); SAY(kept_by(0)); SAY(kept_by(&parcel)); SAY(closed(7)); SAY(racks(24)); SAY(shipped(11));
  struct van v = given(); printf("%d %d %d %d %ld\n", v.driver, v.road, v.full, v.shelf[27] == 0, opened(4)); printf("%ld %ld\n", opened(-1), opened(-1));
}
