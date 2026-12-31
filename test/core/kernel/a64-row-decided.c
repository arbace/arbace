/* A condition that the calls decide, and gcc doesn't know it. Both callers of drive_out give 3, so whoever looks at the calls says that nothing behind `if (n != 3)` ever runs; but gcc is told not to look (`-fno-ipa-cp`), keeps one copy, answers the question about the number with "not known" and leaves the condition in the code, and with it the row that a second asm statement writes behind it: for engines[3], the same that the arm for a number known by heart would have written. The row is in the object, and it proves nothing. So by gcc 15.2 for aarch64 at `-std=gnu11 -ffreestanding -mgeneral-regs-only -O2 -fno-pie -fno-ipa-cp`; without the last flag there is a clone that knows the number, and the one row is the question's.
   A fire brigade: an engine gets a tag on the board. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 -fno-pie -fno-ipa-cp */
/* c2r-gcc-object: a64-row-decided.o */
/* c2r-accepted: drive_out engines+72 rows .engine_tag 1/1 */
/* c2r-mutant: ck-row-asked */
struct engine { int water, hoses; long miles; short axles, buckets; int out; };
struct alarm { int floors, smoke, cats; };
extern int horses, ladders, wind;
int listen_to_the_bell(int stroke);
void call_up(const char *what, int engine, int much, int more);
void blow_the_horn(int engine, int why);
void log_book(const char *when, int engine, int water, int hoses, long miles, int buckets, int out);

struct engine engines[5];
void engine_by_heart(int n);
void engine_from_the_wall(int n);
static inline int drive_out(int n, const struct alarm *a, int streets)
{
	struct engine *e = &engines[n];
	int late = 0;
	if (__builtin_constant_p(n)) {
		/* a tag on the board: 8 bytes, the engine; 4 bytes, how far from them the place lies where it was hung; 2 bytes, how many men; 2 bytes left blank */
		__asm__ volatile("1:\n"
			"	.pushsection .engine_tag, \"a\"\n"
			"	.balign 8\n"
			"	.quad %c0\n"
			"	.word 1b - .\n"
			"	.hword 6, 0\n"
			"	.popsection\n"
			: : "i" (&engines[3]));
		engine_by_heart(n);
	} else
		engine_from_the_wall(n);
	/* whichever other one goes out, number 3 has to stand ready, and its tag is hung up */
	if (n != 3) {
		__asm__ volatile("2:\n"
			"	.pushsection .engine_tag, \"a\"\n"
			"	.balign 8\n"
			"	.quad %c0\n"
			"	.word 2b - .\n"
			"	.hword 6, 0\n"
			"	.popsection\n"
			: : "i" (&engines[3]));
		engines[3].hoses++;
	}
	log_book("in the yard", n, e->water, e->hoses, e->miles, e->buckets, e->out);
	for (int s = 0; s < streets; s++) {
		int crowd = listen_to_the_bell(s) + a->floors;
		if (crowd > 12) { call_up("make way", n, crowd, s); blow_the_horn(n, 1); late++; }
		if (horses < 4) { call_up("a horse is lame", n, horses, s); horses++; late += 2; continue; }
		if (e->axles > 6) { call_up("grease the axle", n, e->axles, late); e->axles = 0; }
		e->miles++;
	}
	if (a->smoke > 5) { call_up("wet cloths", n, a->smoke, late); e->water -= 40; blow_the_horn(n, a->smoke); }
	if (a->floors > ladders) { call_up("a longer ladder", n, a->floors, ladders); ladders++; }
	if (a->cats) { call_up("the cat first", n, a->cats, late); e->buckets--; }
	if (wind > 7) { call_up("the roof next door", n, wind, late); e->hoses -= 1; blow_the_horn(n, 2); }
	if (e->water < 30) { call_up("to the river", n, e->water, late); e->water += 200; }
	if (late > 4) { call_up("only the chimney stands", n, late, a->floors); blow_the_horn(n, 3); }
	e->out++;
	log_book("back again", n, e->water, e->hoses, e->miles, e->buckets, e->out);
	return late;
}
int fire_at_the_mill(const struct alarm *a) { return drive_out(3, a, listen_to_the_bell(9)); }
int fire_in_the_theatre(const struct alarm *a, int streets) { return drive_out(3, a, streets) + horses; }
