/* A statement that can't be read excuses a missing row only where it may stand in the code that has the row in gcc's object (doc/core/SPEC.md §15.34). A skating rink. gcc 15.2 knows that `glide` is always handed 4, answers its question 1 and writes a flag against rinks+0; the Rust answers 0 and has no such row, so the three callers stay in C by name.
   `polish`, a function of its own that none of them calls and whose text names the rink by itself, writes into the same section: c2r doesn't read such a row, but it is in another function's code and says nothing of the one in `glide`'s. The mutant takes a statement anywhere in the unit for an excuse, and the row is gone from the program with a line alone. Arbace's own. */
/* c2r-flags: -O2 -fno-pie */
/* c2r-gcc-object: a64-row-other-hall.o */
/* c2r-left: glide_at_noon a call of glide, its argument 0 asked whether it is a constant and taken for none: gcc's object has a row of rinks in glide */
/* c2r-left: glide_at_night a call of glide, its argument 0 asked whether it is a constant and taken for none: gcc's object has a row of rinks in glide */
/* c2r-left: glide_with_a_lamp a call of glide, its argument 0 asked whether it is a constant and taken for none: gcc's object has a row of rinks in glide */
/* c2r-mutant: key-row-elsewhere */
struct rink { long ice; int skaters, benches; };
struct rink rinks[6];
int music(int);
void whistle(const char *, int);
#define FLAG(c, x) __asm__ volatile("1:\n\t.pushsection .rink_flags, \"a\"\n\t.balign 8\n\t.quad 1b - .\n\t.quad %c0\n\t.popsection\n" : : c (x))
static inline __attribute__((__noinline__)) int glide(int n, int rounds)
{
	struct rink *r = &rinks[n];
	/* whoever knows the rink by heart puts a flag at the first one */
	if (__builtin_constant_p(n))
		FLAG("i", &rinks[0]);
	for (int i = 0; i < rounds; i++) {
		if (music(i) > r->benches) { whistle("mind the edge", n); r->ice -= 2; continue; }
		r->skaters += music(r->skaters);
	}
	return (int)r->ice;
}
int glide_at_noon(int rounds) { return glide(4, rounds); }
int glide_at_night(int rounds) { return glide(4, rounds / 2) + 1; }
int glide_with_a_lamp(int rounds) { return glide(4, music(rounds)); }
int polish(int rounds)
{
	__asm__ volatile("2:\n\t.pushsection .rink_flags, \"a\"\n\t.balign 8\n\t.quad 2b - .\n\t.quad rinks\n\t.popsection");
	return music(rounds);
}
