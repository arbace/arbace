/* object-asm-key-any.c's question where its answer doesn't keep the statement out: a copy without a number would come to it, so the call stays refused by name and its function is C's
   (doc/core/SPEC.md §15.34, item 8), while the function's copies for numbers are printed. A mill's stones. Arbace's own, EPL-1.0. */
/* c2r-switch: C2R_LEAVE */
/* c2r-refused: an index of an asm's address, not a constant here */
/* c2r-left: noon rest midnight dusk */
/* c2r-rows: shim dress */
/* c2r-text: fn c2r_key_grind__1( */
/* c2r-no-text: c2r_key_grind__any */
/* c2r-mutant: key-any-reached */
/* c2r-mutant: shim-given */
#define inline_ static inline __attribute__((__always_inline__))
struct stone { long turned; int worn; };
struct stone stones[4];

inline_ void wear(int *const worn) { __asm__("addl $2, %c0(%%rip)" : : "i"(worn) : "memory", "cc"); }
inline_ int grind(const int which, int sacks)
{
	if (__builtin_constant_p(which))
		sacks++;
	wear(&stones[which].worn);
	stones[which].turned += sacks;
	return sacks;
}

int dawn(int sacks) { return grind(1, sacks) + grind(0, 2); }
/* gcc steps the local to its number, c2r reads no local that is written again */
int noon(int sacks) { int which = 1; which += 2; return grind(which, sacks); }
/* the statement in a function of its own that asks nothing */
inline_ void rest(int which) { wear(&stones[which].worn); }
int midnight(void) { int which = 3; which--; rest(which); return stones[2].worn; }
/* a question whose other arm needs no statement, for `dusk`, which stays in C for a reason of its own; who calls it is Rust and gives it a number, which gcc sees where it has both, and not there: said, a row
   `shim`. Either arm wears the stone alike. Without the other arm gcc would refuse the shim, `dusk` having no number for the statement there */
#define AWAY ((unsigned long)__builtin_frame_address(1) == 0x1d1)
inline_ int dress(const int which, int sacks)
{
	if (__builtin_constant_p(which))
		wear(&stones[which].worn);
	else
		stones[which].worn += 2;
	return sacks + stones[which].worn;
}
static int dusk(int which, int sacks) { if (AWAY) return -1; return dress(which ^ 1, sacks); }
int nightfall(void) { return dusk(2, 5); }
