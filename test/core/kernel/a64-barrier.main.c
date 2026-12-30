/* a64-barrier.c's harness, plain C: a64-barrier.out is gcc 15.2.0's. Arbace's own, EPL-1.0. */
#include <stdio.h>
long draw(long *, long); unsigned short give_back(unsigned short *, unsigned short); unsigned int mark(unsigned int *, unsigned int); unsigned char turned(unsigned char *, unsigned char);
_Bool taken(int *, int), pointed(char **, char *, char *), lit(_Bool *), was(_Bool *, _Bool); int sitter(int *, int, int); char *step(char **, long);
int main(void) {
  long next = 40; unsigned short few = 1; unsigned int set = 1; unsigned char byte = 0x0f; int seat = 0; char row[9], *at = row;
  printf("%ld %ld %ld\n", draw(&next, 2), draw(&next, -3), next); printf("%u %u\n", give_back(&few, 2), few); printf("%x %x\n", mark(&set, 0x30), set); printf("%x %x\n", turned(&byte, 0x3c), byte);
  printf("%d %d %d\n", taken(&seat, 5), taken(&seat, 6), seat); printf("%d %d %d\n", sitter(&seat, 4, 7), sitter(&seat, 5, 8), seat);
  printf("%d %d %d %d\n", (int)(step(&at, 3) - row), pointed(&at, row, row + 1), pointed(&at, row + 3, row + 1), (int)(at - row));
  _Bool lamp = 0; printf("%d %d %d ", lit(&lamp), lit(&lamp), lamp); printf("%d %d %d\n", was(&lamp, 0), was(&lamp, 1), lamp);
  return 0;
}
