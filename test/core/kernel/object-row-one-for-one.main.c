/* object-row-one-for-one.c's harness: each cup poured once, and how many stains the table has against it. Arbace's own, EPL-1.0. */
#include <stdio.h>
struct cup { long sips; int leaves, lumps; };
struct stain { const struct cup *cup; long much, where; };
extern struct cup cups[4];
extern const struct stain __start_tea_stains[], __stop_tea_stains[];
int pour(struct cup *c, int spoons), refill(struct cup *c, int spoons), rinse(struct cup *c, int spoons), steep(struct cup *c, int spoons);
void say(int n, long m) { printf("%d leaves, %ld sips\n", n, m); }
int main(void)
{
	struct cup mine = { 40, 1, 2 };
	int n[4] = { 0 };
	printf("%d\n", pour(&mine, 5)); printf("%d\n", refill(&mine, 5)); printf("%d\n", rinse(&mine, 5)); printf("%d\n", steep(&mine, 5));
	for (const struct stain *s = __start_tea_stains; s < __stop_tea_stains; s++)
		n[s->cup - cups] += (int)s->much;
	printf("stains: %d %d %d %d\n", n[0], n[1], n[2], n[3]);
	return 0;
}
