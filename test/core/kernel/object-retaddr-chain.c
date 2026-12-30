/* The frame of a function's caller (doc/core/SPEC.md §15.36): the word its own frame begins with, where every function keeps a frame pointer. Judged against gcc's
   object of this file, linked with object-retaddr-chain.main.c. Arbace's own, EPL-1.0. */
/* c2r-flags: -fno-omit-frame-pointer */
/* c2r-text: (c2r_fa as *mut *mut u8).read() */
/* c2r-mutant: frame-chain */
extern void step(long *);
void *above(void) { return __builtin_frame_address(1); }
int above_is(void *p, int n) { return __builtin_frame_address(1) == p ? n : -n; }
/* beside the way back: 2 if the caller's frame is P, 1 if it calls from within 64 KiB of `door` */
int stands(const void *p, const char *door)
{
	long off = (const char *)__builtin_return_address(0) - door;
	return (off > -65536 && off < 65536) + 2 * (__builtin_frame_address(1) == p);
}
/* asked in a function put into the one it speaks for: whether the caller's frame lies above HERE, by no more than MOST words */
static inline __attribute__((__always_inline__)) int over(const void *here, long most)
{
	long bytes = (const char *)__builtin_frame_address(1) - (const char *)here;
	return bytes > 0 && bytes / (long)sizeof(long) <= most;
}
/* the caller's frame begins a word above any local here at the least, on either machine, so none is within 0 */
__attribute__((__noinline__)) int stairs(long most) { long foot = most; step(&foot); return over(&foot, foot) ? 5 : 4; }
