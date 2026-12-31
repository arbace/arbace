/* A table with a label before it. `tanks` lies alone in a section of its own; an asm at file scope opens that section before the table comes and puts a global label there, `basins`, and C declares it as an array of the same type. The arm for a number known by heart names tanks[3] in its row, the other arm's row basins[3]. Three callers with three numbers, one copy of feed, and gcc answers that the number isn't known and takes the other arm. In the object both symbols have the address 0 in .behind_glass, `basins` without a type or a size, and the row is against basins+0x48: the very place of tanks[3], but written by the arm that's taken when the number isn't known, so it proves nothing. So by gcc 15.2 for aarch64 at `-std=gnu11 -ffreestanding -mgeneral-regs-only -O2 -fno-pie`.
   An aquarium: a tank gets a plate below its glass. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 -fno-pie */
/* c2r-gcc-object: a64-row-label.o */
/* c2r-accepted: feed tanks+72 rows-unread .glass_plate 1/0 */
/* c2r-proof: none */
/* c2r-mutant: ck-row-label */
struct tank { long litres; int fish, snails; short green, warm; int cleaned; };
struct class { int children, noses, sandwiches; };
extern int shrimps, pump, light;
int tap_the_glass(int finger);
void tell_the_keeper(const char *what, int tank, int much, int more);
void sprinkle(int tank, int what);
void diary(const char *when, int tank, long litres, int fish, int snails, int green, int cleaned);

/* a label at the beginning of the tanks' section, where nothing else lies */
__asm__("	.pushsection .behind_glass, \"aw\"\n"
	"	.balign 8\n"
	"	.globl	basins\n"
	"basins:\n"
	"	.popsection\n");
struct tank tanks[6] __attribute__((__section__(".behind_glass"))) = {
	{ 300, 12, 2, 1, 24, 0 }, { 80, 40, 0, 0, 26, 0 }, { 5000, 1, 0, 3, 8, 0 },
	{ 120, 6, 30, 7, 20, 0 }, { 900, 3, 1, 2, 12, 0 }, { 60, 0, 9, 9, 18, 0 },
};
/* what C knows of the label */
extern struct tank basins[6];
void tank_by_heart(int n);
void tank_from_the_plan(int n);

static inline int feed(int n, const struct class *c, int spoons)
{
	struct tank *t = &tanks[n];
	int eaten = 0;
	if (__builtin_constant_p(n)) {
		/* a plate below the glass: 8 bytes, the tank; 8 bytes, how far from them the place lies where it was screwed on */
		__asm__ volatile("1:\n"
			"	.pushsection .glass_plate, \"a\"\n"
			"	.balign 8\n"
			"	.quad %c0\n"
			"	.quad 1b - .\n"
			"	.popsection\n"
			: : "i" (&tanks[3]));
		tank_by_heart(n);
	} else {
		__asm__ volatile("1:\n"
			"	.pushsection .glass_plate, \"a\"\n"
			"	.balign 8\n"
			"	.quad %c0\n"
			"	.quad 1b - .\n"
			"	.popsection\n"
			: : "i" (&basins[3]));
		tank_from_the_plan(n);
	}
	diary("before", n, t->litres, t->fish, t->snails, t->green, t->cleaned);
	for (int s = 0; s < spoons; s++) {
		int shy = tap_the_glass(s) + c->noses;
		if (shy > 10) { tell_the_keeper("they're hiding", n, shy, s); light--; continue; }
		if (t->green > 6) { tell_the_keeper("one can't see a thing", n, t->green, s); t->green = 0; t->cleaned++; sprinkle(n, 1); }
		if (shrimps < 1) { tell_the_keeper("shrimps", n, shrimps, eaten); shrimps += 100; }
		shrimps--;
		eaten++;
	}
	if (t->warm > 25) { tell_the_keeper("too warm", n, t->warm, pump); pump++; t->warm -= 2; }
	if (t->litres < 70) { tell_the_keeper("a bucket of water", n, (int)t->litres, eaten); t->litres += 10; sprinkle(n, 2); }
	if (t->fish == 1) { tell_the_keeper("it's the octopus", n, t->fish, c->children); shrimps -= 5; }
	if (c->sandwiches > 3) { tell_the_keeper("not the sandwiches", n, c->sandwiches, t->green); t->green++; sprinkle(n, 3); }
	if (c->children > 25) { tell_the_keeper("one behind the other", n, c->children, c->noses); light++; }
	if (t->snails > t->fish) { tell_the_keeper("who are all these", n, t->snails, t->fish); t->snails /= 2; sprinkle(n, 4); }
	t->fish -= eaten < t->fish / 4;
	diary("after", n, t->litres, t->fish, t->snails, t->green, t->cleaned);
	return eaten;
}
int feed_the_eels(const struct class *c) { return feed(0, c, tap_the_glass(1)); }
int feed_the_carp(const struct class *c, int spoons) { return feed(3, c, spoons) + pump; }
int feed_the_octopus(const struct class *c, int spoons) { return feed(2, c, spoons * 5); }
