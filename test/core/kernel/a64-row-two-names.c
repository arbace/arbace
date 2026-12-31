/* One table under two names. In keep_order the arm for a number known by heart names desks[4], and the arm for a number from the plan names places[4]; `places` is only declared before the function, and that it's an alias of `desks` is said behind it. So both arms name one place, and gcc doesn't bring the names together: it writes places+96 into the row, the assembler keeps the name, and the relocation is against the symbol `places`, +0x60, which has the same address and size in the object as `desks`. do_sums has the other way to a second name: `tablets` is declared with the assembler's name `slates`; there the relocation is against `slates`, +0x10, as it would be from the other arm, and of `tablets` nothing is in the object. Three callers with three numbers, one copy of each function, and gcc takes the arm for a number from the plan. So by gcc 15.2 for aarch64 at `-std=gnu11 -ffreestanding -mgeneral-regs-only -O2 -fno-pie`.
   A village school: a desk gets a carving under its lid, a slate a letter on its frame. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 -fno-pie */
/* c2r-gcc-object: a64-row-two-names.o */
/* c2r-accepted: do_sums slates+16 rows-unread .slate_frame 1/0 */
/* c2r-accepted: keep_order desks+96 rows-unread .desk_lid 1/0 */
/* c2r-mutant: ck-row-name */
struct desk { int scratches, inkblots; long pupil; short chewing, gum; int kept_in; };
struct slate { long sums; int wrong, wiped; };
struct lesson { int minutes, rods, holidays; };
extern int chalk, noise, stove;
int look_over_the_glasses(int row);
void say_sharply(const char *what, int desk, int much, int more);
void write_home(int desk, int why);
void class_book(const char *when, int desk, long pupil, int scratches, int inkblots, int chewing, int kept_in);

struct desk desks[6];
/* the pupils say "places" */
extern struct desk places[6];
struct slate slates[5];
/* and the inspector "tablets"; to the assembler they're slates */
extern struct slate tablets[5] __asm__("slates");
void desk_by_heart(int n);
void desk_from_the_plan(int n);
void slate_by_heart(int n);
void slate_from_the_plan(int n);

static inline int keep_order(int n, const struct lesson *l, int rows)
{
	struct desk *d = &desks[n];
	int quiet = 0;
	if (__builtin_constant_p(n)) {
		/* a carving under the lid: 8 bytes, the place where it was cut; 8 bytes, the desk; 8 bytes, its number */
		__asm__ volatile("1:\n"
			"	.pushsection .desk_lid, \"a\"\n"
			"	.balign 8\n"
			"	.quad 1b, %c0, 4\n"
			"	.popsection\n"
			: : "i" (&desks[4]));
		desk_by_heart(n);
	} else {
		__asm__ volatile("1:\n"
			"	.pushsection .desk_lid, \"a\"\n"
			"	.balign 8\n"
			"	.quad 1b, %c0, 4\n"
			"	.popsection\n"
			: : "i" (&places[4]));
		desk_from_the_plan(n);
	}
	class_book("bell", n, d->pupil, d->scratches, d->inkblots, d->chewing, d->kept_in);
	for (int r = 0; r < rows; r++) {
		int whisper = look_over_the_glasses(r) + noise;
		if (whisper > 8) { say_sharply("who was that", n, whisper, r); noise -= 2; continue; }
		if (d->gum) { say_sharply("out with it", n, d->gum, r); d->gum = 0; write_home(n, 1); }
		if (chalk < 2) { say_sharply("fetch chalk", n, chalk, quiet); chalk += 12; }
		quiet++;
	}
	if (d->inkblots > 4) { say_sharply("this is a desk", n, d->inkblots, quiet); d->inkblots = 0; d->scratches++; write_home(n, 2); }
	if (stove < 1) { say_sharply("a log for the stove", n, stove, l->minutes); stove += 3; }
	if (l->holidays < 7) { say_sharply("not yet", n, l->holidays, quiet); noise += 7 - l->holidays; }
	if (d->chewing > 3) { say_sharply("the poor pencil", n, d->chewing, quiet); d->chewing--; }
	if (l->minutes > 50) { say_sharply("sit down", n, l->minutes, noise); noise++; write_home(n, 3); }
	if (quiet < 2) { say_sharply("nobody goes home", n, quiet, l->rods); d->kept_in += 30; write_home(n, 4); }
	d->scratches += rows - quiet;
	class_book("bell again", n, d->pupil, d->scratches, d->inkblots, d->chewing, d->kept_in);
	return quiet;
}
int first_form(const struct lesson *l) { return keep_order(0, l, look_over_the_glasses(0)); }
int second_form(const struct lesson *l, int rows) { return keep_order(4, l, rows) + chalk; }
int third_form(const struct lesson *l, int rows) { return keep_order(5, l, rows + 1); }

extern struct desk places[6] __attribute__((__alias__("desks")));

static inline int do_sums(int n, const struct lesson *l, int sums)
{
	struct slate *s = &slates[n];
	int right = 0;
	if (__builtin_constant_p(n)) {
		/* a letter on the frame: 8 bytes, the slate; 8 bytes, the place where it was burnt in; 8 bytes, the number */
		__asm__ volatile("2:\n"
			"	.pushsection .slate_frame, \"a\"\n"
			"	.balign 8\n"
			"	.quad %c0, 2b, 1\n"
			"	.popsection\n"
			: : "i" (&slates[1]));
		slate_by_heart(n);
	} else {
		__asm__ volatile("2:\n"
			"	.pushsection .slate_frame, \"a\"\n"
			"	.balign 8\n"
			"	.quad %c0, 2b, 1\n"
			"	.popsection\n"
			: : "i" (&tablets[1]));
		slate_from_the_plan(n);
	}
	class_book("sums", n, s->sums, s->wrong, s->wiped, l->minutes, sums);
	while (sums-- > 0) {
		int carried = look_over_the_glasses(sums) - s->wrong;
		if (carried < 0) { say_sharply("and one to carry", n, carried, sums); s->wrong++; continue; }
		if (s->wiped > 9) { say_sharply("a wet sponge", n, s->wiped, right); s->wiped = 0; write_home(n, 5); }
		if (chalk < 1) { say_sharply("no more chalk", n, chalk, right); chalk += 4; }
		s->sums++;
		right += carried > 0;
	}
	if (s->wrong > 5) { say_sharply("all of them again", n, s->wrong, right); s->wrong = 0; s->wiped++; write_home(n, 6); }
	if (right > 10) { say_sharply("who helped you", n, right, l->rods); right -= 2; write_home(n, 7); }
	if (l->minutes < 5) { say_sharply("pencils down", n, l->minutes, right); noise += 3; }
	if (stove > 8) { say_sharply("open the window", n, stove, noise); stove -= 2; }
	if (l->holidays < 1) { say_sharply("run along then", n, l->holidays, right); noise = 0; s->sums = 0; }
	if (s->sums > 400) { say_sharply("a new slate", n, (int)s->sums, right); s->sums = 0; s->wiped = 0; write_home(n, 8); }
	s->wiped += right > 0;
	class_book("wipe", n, s->sums, s->wrong, s->wiped, l->rods, right);
	return right;
}
int sums_for_the_small(const struct lesson *l) { return do_sums(0, l, look_over_the_glasses(3)); }
int sums_for_the_big(const struct lesson *l, int sums) { return do_sums(1, l, sums) - noise; }
int sums_for_the_late(const struct lesson *l, int sums) { return do_sums(3, l, sums * 2); }
