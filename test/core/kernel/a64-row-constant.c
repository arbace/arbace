/* Rows in .rodata that no asm wrote. The arm for a number known by heart writes its row into .rodata itself, an element's address and that of the place, with numbers. The arm for a number from the book has no asm: it fills an object of its own with values of the same look, an element's address and that of a label of the C, and hands it to a function somewhere else; in dress that's a const structure, in grind an array. gcc copies such an object from an image of its first values, and it writes the image into .rodata, as a constant without a name in the object: so there it lies, and looks just like the row. Three callers with three numbers, one copy of each function, and gcc takes the arm for a number from the book; the 56 bytes of .rodata are the two images, 32 and 24, and nothing else. (Two words gcc would build in registers, with no image; from three written out on, a 0 included, and none left out, it makes one. Its strings lie in a section of their own, .rodata.str1.8.) So by gcc 15.2 for aarch64 at `-std=gnu11 -ffreestanding -mgeneral-regs-only -O2 -fno-pie`.
   A windmill: a millstone gets a chalk mark, a sack a tag. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 -fno-pie */
/* c2r-gcc-object: a64-row-constant.o */
/* c2r-accepted: dress stones+32 rows-unread .rodata 1/0 */
/* c2r-accepted: grind sacks+120 rows-unread .rodata 1/0 */
/* c2r-mutant: ck-row-table */
struct sack { long pounds; int rye, wheat; short holes, mice; int ground; };
struct stone { int turns, warm; long dust; };
struct farmer { int sacks, patience, donkeys; };
struct chalk { struct stone *stone; const void *place; long number, spare; };
extern int wind, flour, cats;
int rub_between_the_fingers(int handful);
void call_down(const char *what, int number, int much, int more);
/* these two are somewhere else, and gcc can't look into them */
void chalk_up(const struct chalk *mark, int number);
void nail_to_the_beam(const unsigned long *tag, int number);

struct stone stones[4];
struct sack sacks[8];
void stone_by_heart(int n);
void stone_from_the_book(int n);
void sack_by_heart(int n);
void sack_from_the_book(int n);

static inline int dress(int n, const struct farmer *f, int grooves)
{
	struct stone *s = &stones[n];
	int cut = 0;
	if (__builtin_constant_p(n)) {
		/* a chalk mark: 8 bytes, the stone; 8 bytes, the place where it was drawn; 8 bytes, the number; 8 bytes to spare */
		__asm__ volatile("1:\n"
			"	.pushsection .rodata, \"a\"\n"
			"	.balign 8\n"
			"	.quad %c0, 1b, 2, 0\n"
			"	.popsection\n"
			: : "i" (&stones[2]));
		stone_by_heart(n);
	} else {
		/* a mark like that in C, for the time of a call. The 0 at its end has to stay written: left out, gcc makes no image, takes dress into its callers and knows their numbers */
		const struct chalk mark = { &stones[2], &&cutting, 2, 0 };
		chalk_up(&mark, n);
		stone_from_the_book(n);
	}
	if (s->warm) { call_down("let it cool", n, s->warm, grooves); goto resting; }
cutting:
	while (grooves-- > 0) {
		int deep = rub_between_the_fingers(grooves);
		if (deep > 4) { call_down("not so deep", n, deep, grooves); s->dust += deep; if (cut < 9) continue; goto resting; }
		s->turns = 0;
		cut++;
	}
	if (s->dust > 50) { call_down("open the hatch", n, (int)s->dust, cut); s->dust = 0; }
	return cut;
resting:
	call_down("a pipe first", n, f->patience, cut);
	return -1;
}
int dress_the_lower(const struct farmer *f) { return dress(0, f, rub_between_the_fingers(2)); }
int dress_the_upper(const struct farmer *f, int grooves) { return dress(2, f, grooves) - wind; }
int dress_the_old_one(const struct farmer *f, int grooves) { return dress(3, f, grooves / 2); }

static inline int grind(int n, const struct farmer *f, int hours)
{
	struct sack *s = &sacks[n];
	int fine = 0;
	if (__builtin_constant_p(n)) {
		/* a tag: 8 bytes, its number; 8 bytes, the sack; 8 bytes, the place where it was written */
		__asm__ volatile("2:\n"
			"	.pushsection .rodata, \"a\"\n"
			"	.balign 8\n"
			"	.quad 5, %c0, 2b\n"
			"	.popsection\n"
			: : "i" (&sacks[5]));
		sack_by_heart(n);
	} else {
		/* a tag like that, as an array */
		unsigned long tag[3] = { 5, (unsigned long)&sacks[5], (unsigned long)&&grinding };
		nail_to_the_beam(tag, n);
		sack_from_the_book(n);
	}
	if (wind < 3) { call_down("no wind", n, wind, hours); goto nothing; }
grinding:
	while (hours-- > 0) {
		int grain = rub_between_the_fingers(hours);
		if (grain > 6) { call_down("once more", n, grain, hours); wind--; if (wind > 1) continue; goto nothing; }
		s->pounds -= 2;
		fine++;
	}
	if (s->mice > cats) { call_down("the cat", n, s->mice, cats); cats++; }
	s->ground += fine;
	flour += fine * 2;
	return fine;
nothing:
	call_down("come back tomorrow", n, f->sacks, f->patience);
	return 0;
}
int rye_for_the_baker(const struct farmer *f) { return grind(0, f, rub_between_the_fingers(1)); }
int wheat_for_the_inn(const struct farmer *f, int hours) { return grind(5, f, hours) + flour; }
int oats_for_the_horses(const struct farmer *f, int hours) { return grind(7, f, hours + f->donkeys); }
