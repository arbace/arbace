/* Our own writing: lent.c's other side. */
#include <stdio.h>
struct crate { long eggs[6]; };
long chain(long), back(long), below(long);
long weigh(long hand, const struct crate *c) { long w = hand; for (int i = 0; i < 6; i++) w = w * 7 + c->eggs[i]; return w; }
void pack(struct crate *c, long first) { for (int i = 0; i < 6; i++) c->eggs[i] = first + 10 * i; }
int main(void) { for (long n = 0; n < 5; n++) printf("%ld %ld %ld\n", chain(n), back(n), below(n)); return 0; }
