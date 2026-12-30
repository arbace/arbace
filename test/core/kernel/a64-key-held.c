/* An address that a local holds, as an asm statement's operand, where gcc's object is asked for the statement's row (doc/core/SPEC.md §15.34, item 8): the row is of the object the local's address is made of. A library's shelves:
   a stamp for a book lent, which names a slot of its shelf. The desk isn't inline and each call gives it the same shelf: gcc 15.2 makes a clone for that, with the row, and the calls and the desk stay in C. `count` lends of any
   shelf; the object has no row of it, so it is Rust's. For aarch64; Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 -fno-pie */
/* c2r-gcc-object: a64-key-held.o */
/* c2r-left: morning gcc's object has a row of shelves in desk, which may be this call's */
/* c2r-left: evening gcc's object has a row of shelves in desk, which may be this call's */
/* c2r-left: desk gcc may have a number for it in evening, which stays in C and calls it there */
/* c2r-text: fn count( */
/* c2r-mutant: key-held */
struct shelf { long books; char lent[6]; };
struct shelf shelves[5];
extern int reader(int);

/* the row: how far the slot lies, a mark, how far the place in the code */
static inline __attribute__((__always_inline__)) void stamp(struct shelf *const shelf, const int slot)
{
	const char *const place = shelf->lent + slot;
	__asm__ volatile("5:	dmb	ishst\n	.pushsection .returns, \"a\"\n	.balign 8\n	.8byte %c0 - .\n	.4byte 9\n	.4byte 5b - .\n	.popsection" : : "i"(place));
}
static inline __attribute__((__always_inline__)) void lend(const unsigned n)
{
	shelves[n].books--;
	if (__builtin_constant_p(n))
		stamp(&shelves[n], 2);
}

static __attribute__((__noinline__)) int desk(unsigned n, int who) { lend(n); return reader(who); }
int morning(int who) { return desk(3, who) + 1; }
int evening(int who) { int again = reader(who); return desk(3, again); }
long count(unsigned n) { lend(n); return shelves[n].books; }
