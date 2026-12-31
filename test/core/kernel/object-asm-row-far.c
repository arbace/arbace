/* A number that no signed long holds, added to a pointer, and the sum handed to an inline function whose asm writes a row (doc/core/SPEC.md §15.34): how far into an object that is can't be told, and c2r once ended on the number instead of saying so.
   A lighthouse's log: a lamp nobody lit has a mark far outside every address. Written from that idea alone; judged with object-asm-row-far.main.c, against gcc 15.2's object. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 -fno-pie */
/* c2r-gcc-object */
struct lamp { int turns; const void *lit_by; };
#define NOBODY ((void *) 0x40 + 0xfade000000000000UL)
#define NEVER ((char *) 0x10 - 0x9000000000000000UL)
extern int entries;
struct lamp lamps[3];

/* an entry in the log: where it was written; beside it who is asked about */
static inline __attribute__((__always_inline__)) int logged(const void *who, const void *mark)
{
	__asm__ volatile("1:\n"
		"	.pushsection .lamp_log, \"a\"\n"
		"	.balign 8\n"
		"	.quad 1b\n"
		"	.quad %c0\n"
		"	.popsection\n"
		: : "i" (lamps));
	entries++;
	return who == mark;
}
int unlit(const struct lamp *l) { return logged(l->lit_by, NOBODY); }
int broken(const struct lamp *l) { return logged(l->lit_by, NEVER); }
int second(const void *who) { return logged(who, lamps + 1); }
