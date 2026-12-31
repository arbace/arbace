/* A row whose writer isn't called by its own name. The arm for a number known by heart writes its row itself; the arm for a number from the list has it written by a static function that's declared as an alias of a second, and it's the second that has the asm. Three callers with three numbers, one copy of run_the_press, and gcc takes the arm for a number from the list, but it sees through the alias and takes the writer in: the place in the row lies within run_the_press itself, though no text there says so. Of the writer and its other name nothing is left in the object, neither code nor a symbol. So by gcc 15.2 for aarch64 at `-std=gnu11 -ffreestanding -mgeneral-regs-only -O2 -fno-pie`. (a64-row-by-table.c has a writer that's called by its address in a table.)
   A printing house: a press gets a label. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 -fno-pie */
/* c2r-gcc-object: a64-row-other-name.o */
/* c2r-accepted: run_the_press presses+72 rows-unread .press_label 1/0 */
/* c2r-mutant: ck-row-name */
struct press { long sheets; int ink, jams; short rollers, loose; int cleaned; };
struct job { int pages, colours, tomorrow; };
extern int paper, apprentices;
int hold_up_a_sheet(int number);
void shout_over_the_noise(const char *what, int number, int much, int more);
void stop_everything(int number, int why);
void foreman_notes(const char *when, int number, long sheets, int ink, int jams, int rollers, int cleaned);

struct press presses[5];
void press_by_heart(int n);
void press_from_the_list(int n);

/* who writes the label for press 3 is the apprentice; the list only knows him by another name */
static void apprentice_writes(void)
{
	__asm__ volatile("1:\n"
		"	.pushsection .press_label, \"a\"\n"
		"	.balign 8\n"
		"	.quad %c0\n"
		"	.word 1b - ., 3\n"
		"	.popsection\n"
		: : "i" (&presses[3]));
}
static void somebody_writes(void) __attribute__((__alias__("apprentice_writes")));

static inline int run_the_press(int n, const struct job *j, int hours)
{
	struct press *p = &presses[n];
	int good = 0;
	if (__builtin_constant_p(n)) {
		/* a label: 8 bytes, the press; 4 bytes, how far from them the place lies where it was written; 4 bytes, the number */
		__asm__ volatile("1:\n"
			"	.pushsection .press_label, \"a\"\n"
			"	.balign 8\n"
			"	.quad %c0\n"
			"	.word 1b - ., 3\n"
			"	.popsection\n"
			: : "i" (&presses[3]));
		press_by_heart(n);
	} else {
		somebody_writes();
		press_from_the_list(n);
	}
	foreman_notes("morning", n, p->sheets, p->ink, p->jams, p->rollers, p->cleaned);
	for (int h = 0; h < hours; h++) {
		int grey = hold_up_a_sheet(h) - j->colours;
		if (grey > 5) { shout_over_the_noise("more ink", n, grey, h); p->ink += 4; continue; }
		if (p->loose) { shout_over_the_noise("a screw", n, p->loose, h); p->loose = 0; stop_everything(n, 1); }
		if (paper < 100) { shout_over_the_noise("paper", n, paper, good); paper += 1000; }
		p->sheets += 60;
		good++;
	}
	if (p->jams > 3) { shout_over_the_noise("not again", n, p->jams, good); p->jams = 0; stop_everything(n, 2); }
	if (p->ink > 40) { shout_over_the_noise("it's dripping", n, p->ink, good); p->ink -= 20; }
	if (j->tomorrow) { shout_over_the_noise("all night then", n, j->tomorrow, apprentices); apprentices++; }
	if (j->pages > 300) { shout_over_the_noise("who reads this", n, j->pages, good); paper -= j->pages; }
	if (p->rollers < 2) { shout_over_the_noise("the spare roller", n, p->rollers, good); p->rollers++; stop_everything(n, 3); }
	if (good < 2) { shout_over_the_noise("send them home", n, good, apprentices); apprentices--; }
	p->cleaned += good > 0;
	foreman_notes("evening", n, p->sheets, p->ink, p->jams, p->rollers, p->cleaned);
	return good;
}
int print_the_newspaper(const struct job *j) { return run_the_press(0, j, hold_up_a_sheet(0)); }
int print_the_almanac(const struct job *j, int hours) { return run_the_press(3, j, hours) + paper; }
int print_the_hymns(const struct job *j, int hours) { return run_the_press(4, j, hours + 2); }
