/* a64-address.c's harness, plain C. a64-address.out is gcc 15.2.0's. Arbace's own, EPL-1.0. */
#include <stdio.h>
typedef unsigned int cell;
struct tray { long name; cell cells[8]; };
extern struct tray given;
cell at_param(const cell *), at_member(struct tray *, long), at_static(void), before(const cell *), at_local(cell), pair(unsigned long), plain(cell *), by_name(cell *), total(struct tray *, int);
const cell *third(const cell *);
int main(void) {
  cell *c = given.cells;
  printf("%u %u %u %u %u\n", at_param(c), at_param(c + 6), at_member(&given, 3), at_static(), before(c + 8));
  printf("%u %u %d %u %u %u\n", at_local(30), pair((unsigned long)(c + 4)), (int)(third(c) - c), plain(c), by_name(c), total(&given, 8));
  return 0;
}
