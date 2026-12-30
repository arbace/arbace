/* A macro of the assembler's that an asm statement inside a function defines, uses for one instruction and doesn't take back: from there to the end of the unit its name means something to every asm text, and whoever reads the texts can't be sure of any. Beside it stands one bare question with its row, and all callers give one number; gcc has one clone, cut_a_coat.constprop.0, in which it knows the number, and the row is for bolts[7]. (There must be one copy only: a second one would define the macro again, and the assembler refuses that.) So by gcc 15.2 for aarch64 at `-std=gnu11 -ffreestanding -mgeneral-regs-only -O2 -fno-pie`. (a64-row-purged.c has one that is taken back.)
   A tailor: a bolt of cloth gets a slip in the drawer. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 -fno-pie */
/* c2r-gcc-object: a64-row-unpurged.o */
/* c2r-left: coat_for_the_teacher gcc's object has a row of bolts in cut_a_coat */
/* c2r-left: coat_for_the_groom gcc's object has a row of bolts in cut_a_coat */
/* c2r-mutant: ck-row-macro */
struct bolt { int yards, pins; short moths, chalk; int cut; };
struct customer { int inches, years, buttons; };
extern int thread, needles;
int hold_the_tape(int where);
void mumble(const char *what, int bolt, int much, int more);

struct bolt bolts[9];
void bolt_by_heart(int n);
void bolt_from_the_wall(int n);
static inline int cut_a_coat(int n, const struct customer *c, int fittings)
{
	struct bolt *cloth = bolts + n;
	int inches = 0;
	if (__builtin_constant_p(n)) {
		/* a slip in the drawer: 8 bytes, the bolt; 4 bytes, "cut"; 4 bytes, how far from them the place lies where it was written; 8 bytes left for the price */
		__asm__ volatile("1:\n"
			"	.pushsection .slip_drawer, \"a\"\n"
			"	.balign 8\n"
			"	.quad %c0\n"
			"	.asciz \"cut\"\n"
			"	.word 1b - .\n"
			"	.quad 0\n"
			"	.popsection\n"
			: : "i" (cloth));
		bolt_by_heart(n);
	} else
		bolt_from_the_wall(n);
	/* a breath before the scissors; and the word for it stays in the assembler's head */
	__asm__ volatile(".macro take_breath\n"
		"	yield\n"
		"	.endm\n"
		"	take_breath");
	for (int f = 0; f < fittings; f++) {
		int more = hold_the_tape(f) - c->inches;
		if (more > 3) { mumble("let it out", n, more, f); inches += more; cloth->pins += 2; }
		if (more < -3) { mumble("take it in", n, more, f); inches += more; cloth->chalk++; continue; }
		if (needles < 1) { mumble("where's my needle", n, f, thread); needles += 10; }
		thread--;
	}
	if (cloth->moths) { mumble("look at this hole", n, cloth->moths, inches); cloth->yards -= cloth->moths; cloth->moths = 0; }
	if (c->years < 15) { mumble("he'll grow into it", n, c->years, inches); inches += 6; }
	if (c->buttons > 8) { mumble("so many buttons", n, c->buttons, thread); thread -= c->buttons; }
	if (cloth->yards < 4) { mumble("the end of the bolt", n, cloth->yards, inches); cloth->yards += 25; }
	cloth->cut += c->inches + inches;
	mumble("ready on Friday", n, cloth->cut, inches);
	return inches;
}
int coat_for_the_teacher(const struct customer *c) { return cut_a_coat(7, c, hold_the_tape(3)); }
int coat_for_the_groom(const struct customer *c, int fittings) { return cut_a_coat(7, c, fittings) - needles; }
