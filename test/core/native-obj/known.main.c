/* Our own writing: known.c's other side. */
#include <stdio.h>
int bags(void), labels(unsigned long); int cut(int), family(const int *); unsigned soup(unsigned, _Bool, int);
int main(void) { printf("%d %d %d %d\n", bags(), labels(5000), labels(1 << 20), labels(0)); for (int guests = 1; guests < 6; guests++) printf("%u %u ", soup(guests, 0, guests), soup(9, 1, guests)); int stops = 4; printf("%d %d\n", cut(2), family(&stops)); return 0; }
