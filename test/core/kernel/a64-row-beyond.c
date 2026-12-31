/* A row that names an element of one table, written from an address of the other. `white` and `coloured` are static, of one size, and gcc lays them one right behind the other, `white` the lower: so the asm in the arm that's taken has for its operand `&coloured[2] - 5`, five tubs of 24 bytes back, which is outside of `coloured` and inside of `white`, and its text writes the operand as it is. That step is undefined in C and stands here on purpose: only the object is looked at, and the file is never run (with -Wall add `-Wno-array-bounds`, or gcc warns of it). The assembler names both by their section only: .data+0x30, which is white[2], the very tub that the arm for a number known by heart would have named. Three callers with three numbers, one copy of wash_whites, the arm for a number from the wall. So by gcc 15.2 for aarch64 at `-std=gnu11 -ffreestanding -mgeneral-regs-only -O2 -fno-pie`; where another compiler lays the tables otherwise, the row names something else.
   A laundry: a tub gets a peg on the board. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 -fno-pie */
/* c2r-gcc-object: a64-row-beyond.o */
/* c2r-accepted: wash_whites white+48 rows .peg_board 1/1 */
/* c2r-mutant: ck-row-inside */
struct tub { long water; int shirts, soap; short holes, buttons; int washed; };
struct bundle { int shirts, stains, coins; };
extern int coal, lines_free, rain;
int hold_to_the_light(int shirt);
void tell_the_laundress(const char *what, int tub, int much, int more);
void ring_for_help(int tub, int why);
void book(const char *when, int tub, long water, int shirts, int soap, int holes, int washed);

/* the white tubs and the coloured ones, five of each, along one wall */
static struct tub white[5] = { { 90, 0, 5, 0, 0, 0 }, { 80, 0, 6, 0, 0, 0 }, { 70, 0, 7, 0, 0, 0 }, { 60, 0, 8, 0, 0, 0 }, { 50, 0, 9, 0, 0, 0 } };
static struct tub coloured[5] = { { 40, 0, 1, 0, 0, 0 }, { 41, 0, 2, 0, 0, 0 }, { 42, 0, 3, 0, 0, 0 }, { 43, 0, 4, 0, 0, 0 }, { 44, 0, 5, 0, 0, 0 } };
_Static_assert(sizeof(struct tub) == 24 && sizeof white == 120, "from a coloured tub to the white one of the same number it is 120 bytes, five tubs");
void tub_by_heart(int n);
void tub_from_the_wall(int n);
static inline int wash_whites(int n, const struct bundle *b, int hours)
{
	struct tub *t = &white[n];
	int clean = 0;
	if (__builtin_constant_p(n)) {
		/* a peg on the board: 4 bytes, the tub's number; 4 bytes left blank; 8 bytes, the tub; 8 bytes, how far from them the place lies where it was put in */
		__asm__ volatile("1:\n"
			"	.pushsection .peg_board, \"a\"\n"
			"	.balign 8\n"
			"	.word 2, 0\n"
			"	.quad %c0\n"
			"	.quad 1b - .\n"
			"	.popsection\n"
			: : "i" (&white[2]));
		tub_by_heart(n);
	} else {
		__asm__ volatile("3:\n"
			"	.pushsection .peg_board, \"a\"\n"
			"	.balign 8\n"
			"	.word 2, 0\n"
			"	.quad %c0\n"
			"	.quad 3b - .\n"
			"	.popsection\n"
			: : "i" (&coloured[2] - 5));
		tub_from_the_wall(n);
	}
	book("before the wash", n, t->water, t->shirts, t->soap, t->holes, t->washed);
	for (int h = 0; h < hours; h++) {
		int grey = hold_to_the_light(h) + b->stains;
		if (grey > 9) { tell_the_laundress("once more", n, grey, h); t->soap--; t->water -= 4; continue; }
		if (t->soap < 1) { tell_the_laundress("no soap left", n, h, clean); t->soap += 3; ring_for_help(n, 1); }
		if (coal < 5) { tell_the_laundress("the water is cold", n, coal, h); coal += 20; }
		clean++;
	}
	if (t->water < 20) { tell_the_laundress("fetch water", n, (int)t->water, clean); t->water += 60; ring_for_help(n, 2); }
	if (b->shirts > 12) { tell_the_laundress("a large family", n, b->shirts, clean); t->shirts += b->shirts - 12; }
	if (b->coins < clean) { tell_the_laundress("pay on Monday", n, b->coins, clean); ring_for_help(n, b->coins); }
	if (rain) { tell_the_laundress("hang them in the attic", n, rain, lines_free); lines_free -= clean; }
	if (t->holes > 3) { tell_the_laundress("needle and thread", n, t->holes, t->buttons); t->holes = 0; t->buttons++; }
	if (coloured[n].water > t->water) { tell_the_laundress("borrow from the next", n, coloured[n].soap, t->soap); coloured[n].water -= 5; t->water += 5; }
	t->washed += clean;
	book("after the wash", n, t->water, t->shirts, t->soap, t->holes, t->washed);
	return clean;
}
int whites_for_the_doctor(const struct bundle *b) { return wash_whites(0, b, hold_to_the_light(1)); }
int whites_for_the_inn(const struct bundle *b, int hours) { return wash_whites(2, b, hours) + lines_free; }
int whites_for_the_waiter(const struct bundle *b, int hours) { return wash_whites(4, b, hours + 1); }
