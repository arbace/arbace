/* A file-scope asm that gives a table a second name, and with it a row may name the table's elements in a way that no operand shows. In feed_beast there is one copy for three callers with three numbers, gcc knows no number and calls the arm for a cage that's looked up; the row of cage 3, which the other arm would have written, is in the object all the same, and from the same function: the statement behind both arms writes the other name and the distance as text, and has no operand. The row's relocation doesn't name the table either, but the section, .bss+0x48, because `menagerie` is a local name. saddle_horse beside it is plain: one question, one number for all callers, a clone with its row, and it would prove its number in a unit without that asm. So by gcc 15.2 for aarch64 at `-std=gnu11 -ffreestanding -mgeneral-regs-only -O2 -fno-pie`: feed_beast with a row in .cage_bill, saddle_horse.constprop.0 with one in .horse_bill.
   A circus: a beast or a horse gets a line on the bill by the entrance. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 -fno-pie */
/* c2r-gcc-object: a64-row-alias.o */
/* c2r-accepted: feed_beast cages+72 rows-unread .cage_bill 1/0 */
/* c2r-left: horse_in_the_afternoon gcc's object has a row of horses in saddle_horse */
/* c2r-left: horse_at_night gcc's object has a row of horses in saddle_horse */
/* c2r-mutant: ck-row-name */
struct beast { int hunger, straw; short claws, tricks; int weight, name[2]; };
struct show { int guests, thunder, encores; };
extern int meat, sawdust, applause;
int ask_the_tamer(int what);
void shout_out(const char *what, int beast, int much, int more);
void crack_the_whip(int beast, int why);
void look_it_over(const char *when, int beast, int hunger, int straw, int claws, int tricks, int weight);

/* 1. the cages. The people of the circus call the whole row of them the menagerie; cage 3 has the lion, and his line on the bill is written anew at every feeding */
struct beast cages[6];
_Static_assert(sizeof(struct beast) == 24, "the lion is 72 bytes into the menagerie");
__asm__(".set menagerie, cages");
void beast_by_heart(int n);
void beast_from_the_poster(int n);
static inline int feed_beast(int n, const struct show *s, int buckets)
{
	struct beast *b = &cages[n];
	int eaten = 0;
	if (__builtin_constant_p(n)) {
		/* a line is: 8 bytes, the beast; 4 bytes, how far from them the place lies where it was written; 4 bytes, "big" */
		__asm__ volatile("1:\n"
			"	.pushsection .cage_bill, \"a\"\n"
			"	.balign 8\n"
			"	.quad %c0\n"
			"	.word 1b - .\n"
			"	.asciz \"big\"\n"
			"	.popsection\n"
			: : "i" (&cages[3]));
		beast_by_heart(n);
	} else
		beast_from_the_poster(n);
	__asm__ volatile("2:\n"
		"	.pushsection .cage_bill, \"a\"\n"
		"	.balign 8\n"
		"	.quad menagerie + 72\n"
		"	.word 2b - .\n"
		"	.asciz \"big\"\n"
		"	.popsection\n");
	look_it_over("before the feeding", n, b->hunger, b->straw, b->claws, b->tricks, b->weight);
	for (int k = 0; k < buckets; k++) {
		int bites = ask_the_tamer(k) + b->hunger / 4;
		if (meat < bites) { shout_out("run to the butcher", n, bites, meat); meat += 60; crack_the_whip(n, 1); }
		if (s->thunder > 2) { shout_out("it won't eat in a storm", n, s->thunder, k); b->hunger++; continue; }
		if (bites > 20) { shout_out("mind your fingers", n, bites, k); b->claws++; bites -= 3; }
		meat -= bites;
		eaten += bites;
	}
	b->hunger -= eaten;
	if (b->hunger < 0) { shout_out("asleep before the show", n, b->hunger, eaten); b->hunger = 0; b->tricks--; }
	if (b->straw < 5) { shout_out("fresh straw", n, b->straw, sawdust); b->straw += 12; sawdust -= 3; }
	if (b->claws > 18) { shout_out("the bars are scratched", n, b->claws, eaten); crack_the_whip(n, 2); b->claws = 10; }
	if (s->guests > 300) { shout_out("don't push", n, s->guests, eaten); applause += 5; }
	if (b->weight > 400) { shout_out("the wagon creaks", n, b->weight, eaten); crack_the_whip(n, b->weight); }
	if (s->encores > 1) { shout_out("again, again", n, s->encores, applause); b->hunger += s->encores; }
	b->weight += eaten / 10;
	look_it_over("after the feeding", n, b->hunger, b->straw, b->claws, b->tricks, b->weight);
	return eaten;
}
int feed_before_noon(const struct show *s) { return feed_beast(0, s, ask_the_tamer(1)); }
int feed_the_lion(const struct show *s, int buckets) { return feed_beast(3, s, buckets) + applause; }
int feed_after_the_show(const struct show *s, int buckets) { return feed_beast(5, s, buckets + 2); }

/* 2. the horses. The white one, number 1, opens every show */
struct beast horses[4];
void horse_by_heart(int n);
void horse_from_the_poster(int n);
static inline int saddle_horse(int n, const struct show *s, int rounds)
{
	struct beast *horse = horses + n;
	int jumps = 0;
	if (__builtin_constant_p(n)) {
		__asm__ volatile("1:\n"
			"	.pushsection .horse_bill, \"a\"\n"
			"	.balign 8\n"
			"	.quad %c0\n"
			"	.word 1b - .\n"
			"	.asciz \"wht\"\n"
			"	.popsection\n"
			: : "i" (horse));
		horse_by_heart(n);
	} else
		horse_from_the_poster(n);
	while (rounds-- > 0) {
		int leap = ask_the_tamer(rounds) + horse->tricks;
		if (leap < 0) { shout_out("it stops at the hoop", n, leap, rounds); crack_the_whip(n, 3); continue; }
		if (leap > 12) { shout_out("over the clown", n, leap, jumps); applause += 10; }
		jumps++;
	}
	if (sawdust < 8) { shout_out("the ring is slippery", n, sawdust, jumps); sawdust += 40; }
	if (horse->hunger > 30) { shout_out("sugar", n, horse->hunger, jumps); horse->hunger -= 10; crack_the_whip(n, 4); }
	if (s->guests < 20) { shout_out("a thin house", n, s->guests, jumps); applause--; }
	horse->tricks += jumps / 8;
	horse->straw--;
	look_it_over("after the ring", n, horse->hunger, horse->straw, horse->claws, horse->tricks, horse->weight);
	return jumps;
}
int horse_in_the_afternoon(const struct show *s) { return saddle_horse(1, s, ask_the_tamer(2)); }
int horse_at_night(const struct show *s, int rounds) { return saddle_horse(1, s, rounds) - sawdust; }
