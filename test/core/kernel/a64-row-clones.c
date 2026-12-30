/* A row that an asm statement writes only where gcc knows a number, in `static inline` functions of which gcc keeps clones. 1: the calls hand on two numbers, and there are two clones of the one function, each with its own row at its own element; 2: all calls hand on one number, there is one clone, and its row names the element two after the one in the `"i"` operand, for the asm text itself adds 48 to it. In both the operand is a local pointer, made of the number before it is asked about. So by gcc 15.2 for aarch64 at `-std=gnu11 -ffreestanding -mgeneral-regs-only -O2 -fno-pie -fipa-cp-clone`; without the last flag it takes the function of 1 into its four callers and keeps the clone of 2.
   A bakery: an oven whose number is known beforehand is put on the board by the door. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 -fno-pie -fipa-cp-clone */
/* c2r-gcc-object: a64-row-clones.o */
/* c2r-left: bread_for_the_shop gcc's object has a row of bread in bake_bread */
/* c2r-left: bread_for_the_inn gcc's object has a row of bread in bake_bread */
/* c2r-left: bread_for_the_ship gcc's object has a row of bread in bake_bread */
/* c2r-left: bread_for_the_fair gcc's object has a row of bread in bake_bread */
/* c2r-left: cakes_for_the_shop gcc's object has a row of cake in bake_cakes */
/* c2r-left: cakes_for_a_wedding gcc's object has a row of cake in bake_cakes */
/* c2r-proof: none */
/* c2r-mutant: ck-row-place */
/* c2r-mutant: ck-row-every */
struct oven { long flour; int heat, soot; short trays, cracks; int baked; };
struct order { int loaves, rolls, hurry; };
extern int woodpile, counter, ash;
int look_at_the_dough(int tray);
void shout(int oven, int why);
void chalk_up(const char *what, int oven, int much);

/* 1. the bread ovens: two callers for one and two for another */
struct oven bread[6];
static inline int bake_bread(int oven, const struct order *o, int trays)
{
	struct oven *door = &bread[oven];
	int done = 0;
	/* on the board: 8 bytes, which oven; 4 bytes, how far from them it was asked for; 4 bytes of chalk */
	if (__builtin_constant_p(oven))
		__asm__ volatile("1:\n"
			"	.pushsection .bread_board, \"a\"\n"
			"	.balign 8\n"
			"	.quad %c0\n"
			"	.word 1b - .\n"
			"	.asciz \"hot\"\n"
			"	.popsection\n"
			: : "i" (door));
	for (int t = 0; t < trays; t++) {
		int risen = look_at_the_dough(t) + door->heat / 20;
		if (door->heat < 180) { int logs = o->hurry ? 6 : 3; if (logs > woodpile) { shout(oven, 1); logs = woodpile; } woodpile -= logs; door->heat += logs * 12; door->soot += logs; }
		if (risen < 5) { chalk_up("dough still flat", oven, t); continue; }
		if (door->flour < 40) { shout(oven, 2); door->flour += 200; }
		door->flour -= 40;
		door->heat -= 15;
		if (door->soot > 25) { chalk_up("bread oven swept", oven, door->soot); ash += door->soot; door->soot = 0; }
		if (risen > 14) { chalk_up("loaves gone over", oven, risen); counter -= 1; }
		done += o->loaves < 8 ? o->loaves : 8;
	}
	if (door->cracks > 3) { shout(oven, 3); door->cracks = 0; door->heat = 0; }
	if (door->trays < trays) { chalk_up("bread oven too small", oven, trays); door->trays++; }
	door->baked += done;
	counter += done;
	chalk_up("loaves out", oven, done);
	return done;
}
int bread_for_the_shop(const struct order *o) { return bake_bread(1, o, look_at_the_dough(0)); }
int bread_for_the_inn(const struct order *o, int trays) { return bake_bread(1, o, trays) + ash; }
int bread_for_the_ship(const struct order *o) { return bake_bread(4, o, o->loaves / 8); }
int bread_for_the_fair(const struct order *o, int trays) { return bake_bread(4, o, trays) - woodpile; }

/* 2. the cake ovens: what goes on the board is the oven two further on, which is warmed by the one in use; the asm text counts it */
struct oven cake[7];
_Static_assert(sizeof(struct oven) == 24, "two ovens on are 48 bytes");
static inline int bake_cakes(int oven, const struct order *o, int trays)
{
	long *sack = &cake[oven].flour;
	int done = 0;
	if (__builtin_constant_p(oven))
		__asm__ volatile("1:\n"
			"	.pushsection .cake_board, \"a\"\n"
			"	.balign 8\n"
			"	.quad %c0 + 48\n"
			"	.word 1b - .\n"
			"	.asciz \"wrm\"\n"
			"	.popsection\n"
			: : "i" (sack));
	while (trays-- > 0) {
		int sweet = look_at_the_dough(trays) - cake[oven].soot;
		if (cake[oven].heat > 170) { chalk_up("cakes must wait", oven, cake[oven].heat); cake[oven].heat -= 25; cake[oven + 2].heat += 9; continue; }
		if (cake[oven].heat < 120) { if (woodpile < 2) { shout(oven, 4); break; } woodpile -= 2; cake[oven].heat += 30; cake[oven].soot++; }
		if (sweet < 0) { chalk_up("cakes taste of soot", oven, sweet); ash += cake[oven].soot; cake[oven].soot = 0; }
		if (*sack < 15) { shout(oven, 5); *sack += 90; }
		*sack -= 15;
		cake[oven + 2].heat += 4;
		done += o->rolls < 12 ? o->rolls : 12;
	}
	if (cake[oven].cracks > 2) { shout(oven, 6); cake[oven].cracks = 0; }
	if (done > 60) { chalk_up("cakes for the window", oven, done - 60); counter += 6; done -= 6; }
	cake[oven].baked += done;
	counter += done;
	chalk_up("cakes out", oven, done);
	return done;
}
int cakes_for_the_shop(const struct order *o) { return bake_cakes(3, o, look_at_the_dough(9)); }
int cakes_for_a_wedding(const struct order *o, int trays) { return bake_cakes(3, o, trays) * 2; }
