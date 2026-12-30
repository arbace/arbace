/* Our own writing: operands.c's other side. */
#include <stdio.h>
struct crate { long eggs[6]; };
long left(long), block(long), inner(long);
long weigh(long hand, const struct crate *c) { long w = hand; for (int i = 0; i < 6; i++) w = w * 7 + c->eggs[i]; return w; }
long carry(long hand, struct crate c) { return weigh(hand * 2, &c); }
void pack(struct crate *c, long first) { for (int i = 0; i < 6; i++) c->eggs[i] = first + 10 * i; }
struct crate fetch(long first) { struct crate c; pack(&c, first); return c; }
int main(void) { for (long n = 0; n < 5; n++) printf("%ld %ld %ld\n", left(n), block(n), inner(n)); return 0; }
