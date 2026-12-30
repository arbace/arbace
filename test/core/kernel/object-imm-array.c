/* An array given by its name to a function of an asm immediate that is left to the C shim (C2R_LEAVE=1, doc/core/SPEC.md §15.20 and §15.38): the call the shim
   writes for it named the array's whole address, `&keys`, a pointer of another type, which gcc 14 and later refuse. Judged against gcc's object of
   this file (object-imm-array.main.c). Arbace's own, EPL-1.0. */
/* c2r-switch: C2R_LEAVE */
/* c2r-refused: __builtin_frame_address */
/* c2r-mutant: imm-array */
struct key { int on; int hits; };
static struct key keys[4];
static struct key one;
static inline __attribute__((__always_inline__)) int hit(struct key *key, int n)
{
	__asm__ volatile ("addl %1, %c0(%%rip)" : : "i" (&key->hits), "r" (n) : "memory", "cc");
	return __builtin_frame_address(1) == (void *)1;	/* what c2r has no form of; 0 always */
}
int first(int n) { return hit(keys, n); }
int single(int n) { return hit(&one, n + 1); }
int hits(void) { return keys[0].hits * 100 + keys[1].hits * 10 + one.hits; }
