/* A row in the object that doesn't come from the statement behind the question, though it comes from the same function: in 1 to 3 the inline function has three callers with three numbers, gcc keeps one copy of it, knows no number there and calls the arm for a number from the catalogue; a second statement in the same function writes a row for the same fixed element that the statement in the other arm names. 1: in the arm that's taken, with the constraint "S" in place of "i"; 2: behind both arms, as the second of two rows, 72 bytes past its operand; 3: in the arm that's taken, but into another section, and the first one's own section isn't in the object at all. 4, for contrast: all callers hand on one number, the clone open_almanac.constprop.0 has the question's row and calls the arm for a number known by heart; beside it a plain statement that always runs writes a row for another element into the same section. So by gcc 15.2 for aarch64 at `-std=gnu11 -ffreestanding -mgeneral-regs-only -O2 -fno-pie`.
   A library: a shelf whose number the librarian knows by heart gets a card on the rail. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 -fno-pie */
/* c2r-gcc-object: a64-row-writers.o */
/* c2r-accepted: copy_song songs+180 rows-unread .song_rail 1/0 */
/* c2r-accepted: unroll_map maps+32 rows-unread .map_rail 1/0 */
/* c2r-left: almanac_for_the_bride gcc's object has a row of almanacs in open_almanac */
/* c2r-left: almanac_for_the_farmer gcc's object has a row of almanacs in open_almanac */
/* c2r-mutant: ck-row-operand */
/* c2r-mutant: ck-row-alone */
struct shelf { int books, dust; short gaps, ladder; int lent; };
struct reader { int age, patience, fines; };
extern int in_the_hall, new_books, candles;
int ask_the_librarian(int what);
void note(const char *what, int place, int much, int more);
void hush(int place, int why);
void inventory(const char *when, int place, int books, int dust, int gaps, int ladder, int lent);

/* 1. the maps. The one card is for shelf 2, where the town itself lies; a librarian who has to look the number up hangs it all the same, and asks for the shelf by its symbol */
struct shelf maps[5];
void map_by_heart(int n);
void map_by_the_catalogue(int n);
static inline int unroll_map(int n, const struct reader *r, int hands)
{
	struct shelf *row = maps + n;
	int width = 0;
	if (__builtin_constant_p(n)) {
		__asm__ volatile("1:\n"
			"	.pushsection .map_rail, \"a\"\n"
			"	.balign 8\n"
			"	.quad %c0\n"
			"	.word 1b - .\n"
			"	.word 0\n"
			"	.popsection\n"
			: : "i" (&maps[2]));
		map_by_heart(n);
	} else {
		__asm__ volatile("2:\n"
			"	.pushsection .map_rail, \"a\"\n"
			"	.balign 8\n"
			"	.quad %c0\n"
			"	.word 2b - .\n"
			"	.word 0\n"
			"	.popsection\n"
			: : "S" (&maps[2]));
		map_by_the_catalogue(n);
	}
	inventory("before the maps", n, row->books, row->dust, row->gaps, row->ladder, row->lent);
	for (int h = 0; h < hands; h++) {
		int pull = ask_the_librarian(h) - r->age / 10;
		if (pull > 8) { note("a corner torn", n, pull, h); hush(n, 4); row->gaps++; }
		if (row->dust > 5) { note("a cloud of dust", n, row->dust, h); row->dust -= 5; in_the_hall--; continue; }
		if (pull < 1) { note("it rolls up again", n, pull, width); width = 0; }
		width += pull;
	}
	if (width > 60) { note("wider than the table", n, width, hands); hush(n, 5); row->ladder++; }
	if (r->patience < 2) { note("folded wrongly", n, r->patience, width); row->gaps += 2; }
	if (row->books > 90) { note("no room for more maps", n, row->books, new_books); new_books--; row->books -= 10; }
	if (candles > 30) { note("mind the candles", n, candles, width); candles -= 2; hush(n, candles); }
	if (row->lent > 40) { note("the maps come home", n, row->lent, in_the_hall); row->books += row->lent; row->lent = 0; }
	if (r->fines > 10) { note("look, don't borrow", n, r->fines, width); in_the_hall++; }
	row->dust++;
	inventory("after the maps", n, row->books, row->dust, row->gaps, row->ladder, row->lent);
	return width;
}
int maps_for_the_postman(const struct reader *r) { return unroll_map(0, r, ask_the_librarian(2)); }
int maps_for_the_mayor(const struct reader *r, int hands) { return unroll_map(2, r, hands) - candles; }
int maps_for_the_sailor(const struct reader *r, int hands) { return unroll_map(4, r, hands + 1); }

/* 2. the songs, whose shelves are broader. The carols fill shelf 3 and, two further on, shelf 5. Whoever knows the number by heart hangs a card for 5; and in the end both get theirs at one go, whoever it was */
struct songbooks { int books, dust; short gaps, ladder; int lent, pages[5]; };
struct songbooks songs[9];
_Static_assert(sizeof(struct songbooks) == 36, "from shelf 3 to shelf 5 it is 72 bytes");
void song_by_heart(int n);
void song_by_the_catalogue(int n);
static inline int copy_song(int n, const struct reader *r, int verses)
{
	struct songbooks *row = &songs[n];
	int ink = 0;
	if (__builtin_constant_p(n)) {
		__asm__ volatile("3:\n"
			"	.pushsection .song_rail, \"a\"\n"
			"	.balign 8\n"
			"	.quad %c0\n"
			"	.asciz \"hum\"\n"
			"	.word 3b - .\n"
			"	.popsection\n"
			: : "i" (&songs[5]));
		song_by_heart(n);
	} else
		song_by_the_catalogue(n);
	__asm__ volatile("4:\n"
		"	.pushsection .song_rail, \"a\"\n"
		"	.balign 8\n"
		"	.quad %c0\n"
		"	.asciz \"hum\"\n"
		"	.word 4b - .\n"
		"	.quad %c0 + 72\n"
		"	.asciz \"hum\"\n"
		"	.word 4b - .\n"
		"	.popsection\n"
		: : "i" (&songs[3]));
	inventory("before the songs", n, row->books, row->dust, row->gaps, row->ladder, row->lent);
	for (int v = 0; v < verses; v++) {
		int lines = 4 + ask_the_librarian(v) % 5;
		if (r->patience < v) { note("the rest from memory", n, v, verses); break; }
		if (ink + lines > 70) { note("the pen runs dry", n, ink, lines); hush(n, 6); ink = 0; new_books--; }
		if (lines == 6) { note("a chorus", n, v, lines); lines *= 2; in_the_hall += 2; }
		ink += lines;
	}
	if (in_the_hall > 20) { note("they all join in", n, in_the_hall, ink); hush(n, in_the_hall); in_the_hall = 20; }
	if (row->books < 3) { note("few songs left", n, row->books, new_books); row->books += 2; new_books -= 2; }
	if (row->gaps > row->books) { note("more gaps than songs", n, row->gaps, row->books); row->gaps /= 2; }
	if (r->age > 70) { note("the old tune", n, r->age, ink); row->lent++; hush(n, 7); }
	if (candles < 2) { note("sung in the dark", n, candles, ink); candles += 6; }
	if (row->dust > 30) { note("nobody sings these", n, row->dust, ink); row->dust = 0; }
	row->ladder = 0;
	inventory("after the songs", n, row->books, row->dust, row->gaps, row->ladder, row->lent);
	return ink;
}
int songs_for_the_choir(const struct reader *r) { return copy_song(2, r, ask_the_librarian(3)); }
int songs_for_the_wedding(const struct reader *r, int verses) { return copy_song(5, r, verses) + in_the_hall; }
int songs_for_the_sailor(const struct reader *r, int verses) { return copy_song(7, r, verses | 1); }

/* 3. the letters. Shelf 3 has the locks; who had to look the number up hangs its card on the rail of the archive downstairs */
struct shelf letters[6];
void letter_by_heart(int n);
void letter_by_the_catalogue(int n);
static inline int seal_letters(int n, const struct reader *r, int sheets)
{
	struct shelf *row = &letters[n];
	int wax = 0;
	if (__builtin_constant_p(n)) {
		__asm__ volatile("1:\n"
			"	.pushsection .letter_rail, \"a\"\n"
			"	.balign 8\n"
			"	.quad %c0\n"
			"	.word 1b - .\n"
			"	.word 0\n"
			"	.popsection\n"
			: : "i" (&letters[3]));
		letter_by_heart(n);
	} else {
		__asm__ volatile("2:\n"
			"	.pushsection .archive_rail, \"a\"\n"
			"	.balign 8\n"
			"	.quad %c0\n"
			"	.word 2b - .\n"
			"	.word 0\n"
			"	.popsection\n"
			: : "i" (&letters[3]));
		letter_by_the_catalogue(n);
	}
	inventory("before the letters", n, row->books, row->dust, row->gaps, row->ladder, row->lent);
	do {
		int folds = ask_the_librarian(sheets);
		if (folds > 7) { note("cannot be folded again", n, folds, sheets); hush(n, 8); folds = 7; }
		if (candles < 1) { note("no flame for the wax", n, wax, sheets); candles += 3; continue; }
		if (r->fines > folds) { note("kept as a pledge", n, r->fines, folds); row->books++; }
		wax += folds;
	} while (--sheets > 0);
	if (wax > 25) { note("wax on the carpet", n, wax, candles); hush(n, wax); candles--; }
	if (row->books > 200) { note("tie them in bundles", n, row->books, wax); row->books /= 10; }
	if (row->lent > 0) { note("a letter is missing", n, row->lent, wax); hush(n, 9); row->lent--; }
	if (r->age < 18) { note("not for your eyes", n, r->age, wax); in_the_hall--; }
	if (row->dust > 15) { note("the ink has faded", n, row->dust, wax); row->dust -= 15; row->gaps++; }
	if (new_books > 40) { note("the binder has no time", n, new_books, wax); new_books -= 4; }
	row->ladder++;
	inventory("after the letters", n, row->books, row->dust, row->gaps, row->ladder, row->lent);
	return wax;
}
int letters_for_the_widow(const struct reader *r) { return seal_letters(1, r, ask_the_librarian(4)); }
int letters_for_the_notary(const struct reader *r, int sheets) { return seal_letters(3, r, sheets) + new_books; }
int letters_for_the_sailor(const struct reader *r, int sheets) { return seal_letters(5, r, sheets - 1); }

/* 4. the almanacs. All ask for this year's, on shelf 2; and every time the bare shelf 0, where next year's will stand, gets its card as well */
struct shelf almanacs[4];
void almanac_by_heart(int n);
void almanac_by_the_catalogue(int n);
static inline int open_almanac(int n, const struct reader *r, int days)
{
	struct shelf *row = &almanacs[n];
	int rain = 0;
	if (__builtin_constant_p(n)) {
		__asm__ volatile("1:\n"
			"	.pushsection .almanac_rail, \"a\"\n"
			"	.balign 8\n"
			"	.quad %c0\n"
			"	.word 1b - .\n"
			"	.word 0\n"
			"	.popsection\n"
			: : "i" (row));
		almanac_by_heart(n);
	} else
		almanac_by_the_catalogue(n);
	for (int d = 0; d < days; d++) {
		int sky = ask_the_librarian(d);
		if (sky < 0) { note("a page is missing", n, d, sky); row->gaps++; continue; }
		if (sky > 6) { note("rain, it says", n, d, sky); rain++; }
	}
	__asm__ volatile("5:\n"
		"	.pushsection .almanac_rail, \"a\"\n"
		"	.balign 8\n"
		"	.quad %c0\n"
		"	.word 5b - .\n"
		"	.word 0\n"
		"	.popsection\n"
		: : "i" (&almanacs[0]));
	if (rain > 3) { note("take an umbrella", n, rain, days); hush(n, 10); in_the_hall++; }
	if (row->dust > 2) { note("last year's dust", n, row->dust, rain); row->dust = 0; }
	if (r->patience < days) { note("read it yourself", n, r->patience, days); hush(n, 11); }
	if (row->books < 2) { note("order one more", n, row->books, new_books); new_books++; row->books++; }
	row->lent++;
	inventory("after the almanacs", n, row->books, row->dust, row->gaps, row->ladder, row->lent);
	return rain;
}
int almanac_for_the_farmer(const struct reader *r) { return open_almanac(2, r, ask_the_librarian(5)); }
int almanac_for_the_bride(const struct reader *r, int days) { return open_almanac(2, r, days) + candles; }
