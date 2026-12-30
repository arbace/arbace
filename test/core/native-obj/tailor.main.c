/* Our own writing. */
#include <stdio.h>
#include <stdlib.h>
struct cloth { long ells; int price; unsigned char colour; signed char pattern; unsigned short yarn; };
long ells(long), let_out(long, int), pair(long), yards(long); int price(int), pattern(int); unsigned colour(int); _Bool fits(long, long); void sew(struct cloth *, long);
int main(void) {
  static const long at[] = { 0, 1, -1, 127, 128, 255, 256, 65535, 65536, 2147483647, 2147483648, -2147483649, 1234567890123 };
  for (unsigned i = 0; i < sizeof at / sizeof *at; i++) {
    long a = at[i]; struct cloth c = { 1, 2, 3, 4, 5 }; sew(&c, a);
    printf("%ld %d %d %u %ld %d%d%d %ld | %ld %d %d %d %d\n", ells(a), price((int) (a & 0xffffff)), pattern((int) a), colour((int) a), let_out(a, (int) i - 5), fits(a, 100), fits(100, a), fits(a, a), pair(a),
           c.ells, c.price, c.colour, c.pattern, c.yarn);
  }
  printf("%ld %ld\n", yards(1), yards(20));
  return 0;
}
