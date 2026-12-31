/* A row whose writer is called by its address in a const table. The arm for a number known by heart writes its row itself; the arm for a number from the list has it written by whoever is the second in `writers`, and that's a static function with an asm of its own. Three callers with three numbers, one copy of draw_on_the_stone, and gcc takes the arm for a number from the list, but it reads the table and takes the writer in: the place in the row lies within draw_on_the_stone itself, though no text there says so. Of the table and the functions in it nothing is left in the object, neither code nor a symbol. So by gcc 15.2 for aarch64 at `-std=gnu11 -ffreestanding -mgeneral-regs-only -O2 -fno-pie`. (a64-row-other-name.c has a writer that's called by another name.)
   A lithographer's shop: a stone gets a label. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 -fno-pie */
/* c2r-gcc-object: a64-row-by-table.o */
/* c2r-accepted: draw_on_the_stone stones+80 rows-unread .stone_label 1/0 */
/* c2r-mutant: ck-row-run */
struct stone { int width, cracks; long prints; };
struct job { int pages, colours, tomorrow; };
extern int paper, apprentices, lead;
int hold_up_a_sheet(int number);
void shout_over_the_noise(const char *what, int number, int much, int more);
void stop_everything(int number, int why);
void foreman_notes(const char *when, int number, long sheets, int ink, int jams, int rollers, int cleaned);

struct stone stones[6];
void stone_by_heart(int n);
void stone_from_the_list(int n);

/* the stones have a list of writers, by address, that never changes */
static void widow_writes(void)
{
	__asm__ volatile("2:\n"
		"	.pushsection .stone_label, \"a\"\n"
		"	.balign 8\n"
		"	.quad %c0\n"
		"	.word 5\n"
		"	.word 2b - .\n"
		"	.popsection\n"
		: : "i" (&stones[5]));
}
static void nobody_writes(void) { lead--; }
static void (*const writers[2])(void) = { nobody_writes, widow_writes };

static inline int draw_on_the_stone(int n, const struct job *j, int evenings)
{
	struct stone *s = &stones[n];
	int lines = 0;
	if (__builtin_constant_p(n)) {
		/* a label: 8 bytes, the stone; 4 bytes, the number; 4 bytes, how far from them the place lies where it was written */
		__asm__ volatile("2:\n"
			"	.pushsection .stone_label, \"a\"\n"
			"	.balign 8\n"
			"	.quad %c0\n"
			"	.word 5\n"
			"	.word 2b - .\n"
			"	.popsection\n"
			: : "i" (&stones[5]));
		stone_by_heart(n);
	} else {
		writers[1]();
		stone_from_the_list(n);
	}
	foreman_notes("chalk", n, s->prints, s->width, s->cracks, j->colours, evenings);
	while (evenings-- > 0) {
		int crooked = hold_up_a_sheet(evenings) + s->cracks;
		if (crooked > 7) { shout_over_the_noise("rub it out", n, crooked, evenings); lines--; continue; }
		if (s->cracks > 2) { shout_over_the_noise("mind the crack", n, s->cracks, lines); s->width -= 5; stop_everything(n, 4); }
		if (lead < 3) { shout_over_the_noise("a pencil", n, lead, lines); lead += 6; }
		s->prints++;
		lines += 9 - crooked;
	}
	if (s->width < 30) { shout_over_the_noise("too narrow", n, s->width, lines); lines /= 2; stop_everything(n, 5); }
	if (j->colours > 3) { shout_over_the_noise("another stone for each", n, j->colours, lines); s->prints -= j->colours; }
	if (s->prints > 700) { shout_over_the_noise("grind it off", n, (int)s->prints, lines); s->prints = 0; s->width--; stop_everything(n, 6); }
	if (apprentices > 5) { shout_over_the_noise("don't lean on it", n, apprentices, lines); s->cracks++; }
	if (j->pages > 1) { shout_over_the_noise("only one side", n, j->pages, lines); paper += j->pages; }
	if (lines > 90) { shout_over_the_noise("a whole town", n, lines, s->width); stop_everything(n, 7); }
	s->prints += lines > 0;
	if (paper < j->pages) { shout_over_the_noise("cut it in two", n, paper, lines); paper *= 2; stop_everything(n, 8); }
	foreman_notes("dry", n, s->prints, s->width, s->cracks, j->tomorrow, lines);
	return lines;
}
int draw_the_theatre_bill(const struct job *j) { return draw_on_the_stone(1, j, hold_up_a_sheet(4)); }
int draw_the_map(const struct job *j, int evenings) { return draw_on_the_stone(5, j, evenings) + lead; }
int draw_the_label_for_soap(const struct job *j, int evenings) { return draw_on_the_stone(2, j, evenings * 2); }
