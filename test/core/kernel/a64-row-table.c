/* A row that no question wrote, in the very section and of the very look: two words, the address of a slot and a place in the code. The arm for a number known by heart would write it by asm; but the three callers have three numbers, gcc keeps one copy of sort_letters and takes the arm for a number from the wall. The one row that's in .sorting_frame is a static array of the function's own C, put there by its attributes, with a slot's address and that of a label, `&&stamped`. (gcc makes no clone and no second copy of a function whose label's address stands in a static object; if all callers gave one number, it would know it all the same.) So by gcc 15.2 for aarch64 at `-std=gnu11 -ffreestanding -mgeneral-regs-only -O2 -fno-pie`.
   A post office: letters are sorted into slots, and a pair on the frame says which slot and where. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 -fno-pie */
/* c2r-gcc-object: a64-row-table.o */
/* c2r-accepted: sort_letters slots+72 rows-unread .sorting_frame 1/0 */
/* c2r-mutant: ck-row-table */
struct slot { int letters, stamps; long weight; short torn, late; };
struct sack { int letters, coins, wet; };
extern int postage, bicycles;
int read_the_address(int letter);
void postmark(const char *what, int slot, int much, int more);

struct slot slots[6];
void slot_by_heart(int n);
void slot_from_the_wall(int n);
static inline int sort_letters(int n, const struct sack *s)
{
	/* a pair on the frame: the slot, and the place in the code that has to do with it */
	static const void *frame_pair[] __attribute__((__used__, __section__(".sorting_frame"))) = { &slots[3], &&stamped };
	struct slot *row = &slots[n];
	int sorted = 0;
	if (__builtin_constant_p(n)) {
		__asm__ volatile("1:\n"
			"	.pushsection .sorting_frame, \"aw\"\n"
			"	.balign 8\n"
			"	.quad %c0, 1b\n"
			"	.popsection\n"
			: : "i" (&slots[3]));
		slot_by_heart(n);
	} else
		slot_from_the_wall(n);
	for (int l = 0; l < s->letters; l++) {
		if (read_the_address(l) != n) { row->late++; continue; }
		sorted++;
	}
	if (sorted > 0) {
stamped:
		row->stamps += sorted;
		postage += sorted * 2;
	}
	if (s->wet) { postmark("dry them first", n, s->wet, sorted); row->torn += s->wet; }
	row->letters += sorted;
	return sorted;
}
int letters_for_the_hill(const struct sack *s) { return sort_letters(1, s); }
int letters_by_bicycle(const struct sack *s) { return sort_letters(3, s) / (bicycles + 1); }
int letters_for_the_harbour(const struct sack *s) { return sort_letters(5, s) + postage; }
