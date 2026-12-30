/* object-asm-key-written.c's statement at a call whose pointer is no constant, the buoy that a ship steers for: gcc's "impossible constraint", and c2r refuses the call by name. The call beside it is one that c2r takes, and what a function writes to its own parameter before such a call is no constant either
   (doc/core/SPEC.md §15.34). Arbace's own, EPL-1.0. */
/* c2r-refused: its argument 0 an asm immediate, an address no constant here */
struct buoy { short depth[3]; char light; long passed; };
struct ship { long tons; const struct buoy *ahead; };
static struct buoy north, south;

static inline __attribute__((__always_inline__)) const void *sighted(const void *spot)
{
	__asm__("leaq 8+%c[named](%%rip), %[seen]\n\tsubq $8, %[seen]" : [seen] "=r"(spot) : [named] "i"(spot) : "cc");
	return spot;
}

const struct buoy *home(void) { south.passed = 1; return sighted(&north); }
short under(struct ship *s) { s->tons -= 5; const struct buoy *b = sighted(s->ahead); return b->depth[0]; }
