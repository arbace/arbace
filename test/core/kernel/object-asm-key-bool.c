/* kernel-survey-2-1226 (doc/core/SPEC.md §15.34): a number an asm's address depends on, given to a parameter of type _Bool: 0 or 1, whatever the
   number's low byte is; to a narrow integer its low bits. Arbace's own, EPL-1.0. */
/* c2r-text: c2r_key_at__1 */
/* c2r-no-text: c2r_key_at__5 */
/* c2r-mutant: key-bool */
struct key { int on; };
struct key keys[8] = { { 10 }, { 11 }, { 12 }, { 13 }, { 14 }, { 15 }, { 16 }, { 17 } };
static inline __attribute__((__always_inline__)) int value(struct key *key)
{
	int r;
	asm("movl %c1(%%rip), %0" : "=r" (r) : "i" (key), "m" (*key));
	return r;
}
static inline __attribute__((__always_inline__)) int at(_Bool n) { return value(&keys[n]); }
static inline __attribute__((__always_inline__)) int low(unsigned char n) { return value(&keys[n]); }
static inline __attribute__((__always_inline__)) int via(int n) { return at(n) * 100 + low(n); }
int truths(void) { return at(5) * 100 + at(0); }
int wide(void) { return at(256) * 100 + at(1L << 40); }
int bytes(void) { return low(258) * 100 + low(7); }
int passed(void) { return via(262); }
