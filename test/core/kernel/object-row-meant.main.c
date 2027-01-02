/* object-row-meant.c's harness: each function once or twice, and how many tags each book of the table has. Arbace's own. */
#include <stdio.h>
struct crate { long weight; int owner, bay; };
struct tag { const struct crate *crate; long book, where; };
extern struct crate crates[3], parcels[2];
extern const struct tag __start_ferry_tags[], __stop_ferry_tags[];
int weigh(struct crate *c, int fare), shelve(struct crate *c, int fare), tally(struct crate *c, int fare), claim(struct crate *c, int fare), idle(struct crate *c, int fare);
void say(int n, long m) { printf("bay %d, %ld\n", n, m); }
int main(void)
{
	struct crate mine[2] = { { 40, 7, 0 }, { 50, 8, 0 } };
	int n[6] = { 0 }, ours[6] = { 0 };
	printf("%d\n", weigh(mine, 3)); printf("%d\n", weigh(mine, 4)); printf("%d\n", shelve(mine, 3)); printf("%d\n", tally(mine, 3)); printf("%d\n", claim(mine, 3)); printf("%d\n", idle(mine, 3));
	for (const struct tag *t = __start_ferry_tags; t < __stop_ferry_tags; t++) {
		n[t->book]++;
		ours[t->book] += t->crate == &parcels[1];
	}
	printf("tags: %d %d %d %d %d, the office's: %d %d %d %d %d\n", n[1], n[2], n[3], n[4], n[5], ours[1], ours[2], ours[3], ours[4], ours[5]);
	return 0;
}
