/* object-align-handed.c's harness. The hives of the hedge stand 40 paces past a post by this: `stile`, 40 bytes at a multiple of 256, is in their section, and this file is linked first, so they all follow it, each a whole number of 256 bytes long and at a multiple of 8. Each line has the hive's honey and frames, read here through the address the unit gave as a number; the paces past a post as this file reckons them from that number; and the two answers the unit noted, which are the same if nobody assumed anything.
   Arbace's own, EPL-1.0. */
#include <stdio.h>
struct hive { long honey; short queens; int frames; unsigned char label[5]; } __attribute__((__aligned__(256)));
struct note { unsigned long reached, named; };
typedef unsigned long tend(int, struct note *);
tend tend_clover, tend_heather, tend_thyme, tend_sage, tend_borage, tend_apple, tend_cherry, tend_plum;
static char stile[40] __attribute__((__aligned__(256), __section__(".hedge"))) = "along the hedge";
static int visit(const char *name, tend *t, int n)
{
	struct note note = { 999, 999 };
	volatile unsigned long at = t(n, &note);
	const struct hive *h = (const struct hive *)at;
	printf("%-8s honey %ld, frames %d; stands at %lu, reached %lu, named %lu\n", name, h->honey, h->frames, at % 256, note.reached, note.named);
	return at % 256 != 0;
}
int main(void)
{
	int off = 0;
	printf("%s\n", stile);
	off += visit("clover", tend_clover, 3);
	off += visit("heather", tend_heather, 21);
	off += visit("thyme", tend_thyme, 2);
	off += visit("sage", tend_sage, 9);
	off += visit("borage", tend_borage, 6);
	printf("%d of 5 past a post\n", off);
	printf("in the orchard\n");
	off = visit("apple", tend_apple, 3);
	off += visit("cherry", tend_cherry, 21);
	off += visit("plum", tend_plum, 2);
	printf("%d of 3 past a post\n", off);
	return 0;
}
