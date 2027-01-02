/* object-const-p-range-own.c's harness: a day at the ferry. Arbace's own. */
#include <stdio.h>
typedef unsigned u32;
struct crate { u32 kind : 3, heavy : 5; signed char tilt; };
int byte_of(u32), counted(u32), once_more(u32), chosen(int), made(unsigned char), field(const struct crate *), asked_scale(u32), fixed(u32), either(u32, u32), neither(u32, u32), a_bicycle(void), a_cart(u32), a_lorry(u32);
int main(void) {
  static const u32 loads[] = { 0, 1, 2, 3, 5, 12, 15, 40, 41, 127, 255, 4000, 4294967295u };
  for (unsigned k = 0; k < sizeof loads / sizeof *loads; k++) {
    u32 n = loads[k];
    struct crate c = { n & 7, n & 31, (signed char) n };
    printf("%u: %d %d %d %d %d %d", n, byte_of(n), counted(n), once_more(n), chosen((int) n), made((unsigned char) n), field(&c));
    printf(" %d %d %d %d", asked_scale(n), fixed(n), either(n, k & 3), neither(n, k));
    printf(" %d %d %d\n", a_bicycle(), a_cart(n), a_lorry(n));
  }
  return 0;
}
