/* object-align-inside.c's harness. The puppets in the box lie 48 past a multiple of 64 by this: `lid`, 48 bytes at a multiple of 64, is in their section, `guest`, defined here, is kept behind it by `no_reorder` at both, and this file is linked first, so the unit's follow, each 64 bytes long and at a multiple of 8. (48 is a multiple of 16, which gcc on x86-64 wants where it copies a whole object of such a type.) Each line has what a helper gave, the low bits of the address as it says and, in brackets, as reckoned here.
   Where the sock lies in its function's frame is the compiler's affair, so for that one no number is printed: it is played eight times, each time from 16 bytes deeper on the stack, and the line says how often the helper's low bits were the right ones. Arbace's own, EPL-1.0. */
#include <stdio.h>
struct puppet { long strings; int paint; short nose, hats; unsigned char voice[8]; } __attribute__((__aligned__(64)));
struct bill { unsigned long at, past; long gave; };
typedef void play(int, struct bill *);
play play_the_prince, play_the_ghost, play_the_old_king, play_the_young_king, play_the_guest, play_with_a_sock, clean_the_stage;
static char lid[48] __attribute__((__aligned__(64), __section__(".puppet_box"), __no_reorder__)) = "out of the box";
struct puppet guest __attribute__((__aligned__(8), __section__(".puppet_box"), __no_reorder__)) = { 20, 7, 0, 4, "aAccent" };
static void show(const char *name, play *p, int n, int is_puppet)
{
	struct bill b = { 0, 99, -1 };
	p(n, &b);
	volatile unsigned long at = b.at;
	printf("%-16s %6ld, %lu past (%lu)", name, b.gave, b.past, at % 64);
	if (is_puppet) {
		const struct puppet *q = (const struct puppet *)at;
		printf("; strings %ld, paint %d, nose %d, hats %d, voice %d", q->strings, q->paint, q->nose, q->hats, q->voice[0]);
	}
	printf("\n");
}
static int deeper(int steps, int n, long *gave)
{
	volatile char *room = __builtin_alloca(16 * steps + 16);
	struct bill b = { 0, 99, -1 };
	room[0] = 0;
	play_with_a_sock(n, &b);
	volatile unsigned long at = b.at;
	*gave = b.gave;
	return b.past == at % 64;
}
int main(void)
{
	int right = 0;
	long gave = 0, all = 0;
	printf("%s\n", lid);
	show("prince", play_the_prince, 3, 1);
	show("prince", play_the_prince, 1, 1);
	show("ghost", play_the_ghost, 4, 1);
	show("ghost", play_the_ghost, 5, 1);
	show("old king", play_the_old_king, 2, 1);
	show("young king", play_the_young_king, 6, 1);
	show("guest", play_the_guest, 8, 1);
	show("stage", clean_the_stage, 30, 0);
	for (int i = 0; i < 8; i++) { right += deeper(i, 4, &gave); all += gave; }
	printf("sock: %ld, in all %ld, right %d times of 8\n", gave, all, right);
	return 0;
}
