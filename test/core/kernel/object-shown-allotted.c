/* A size that tells what was asked for (doc/core/SPEC.md §15.55): a cooper orders a barrel of so many staves from a yard whose declaration says that what it gives is as large as asked, `alloc_size`. A condition on the size of the barrel is then one on the staves: gcc 15.2 keeps the call in `cooper` (-O1, -O2, -Os). `wheeler` orders where nothing is said, and tells the barrel from none: the call goes. The mutant takes whatever a function of another unit gave for something that hangs on nothing. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 -fno-strict-overflow */
/* c2r-refused: cooper: an assertion c2r cannot decide */
/* c2r-printed: wheeler */
/* c2r-gcc-refuses: call to 'counted' declared with attribute error */
/* c2r-mutant: witness-allotted */
#define ALWAYS static inline __attribute__((__always_inline__))
void counted(void) __attribute__((__error__("the staves are counted")));
void *yard(unsigned long) __attribute__((__alloc_size__(1)));
void *heap(unsigned long);
int roll(void *, unsigned long);
int cooper(unsigned long staves)
{
	void *barrel = yard(staves);
	if (__builtin_dynamic_object_size(barrel, 0) != 9) return 0;
	if (__builtin_constant_p(staves)) counted();
	return roll(barrel, staves);
}
int wheeler(unsigned long spokes)
{
	void *wheel = heap(spokes);
	if (!wheel) return 0;
	if (__builtin_constant_p(spokes)) counted();
	return roll(wheel, spokes);
}
