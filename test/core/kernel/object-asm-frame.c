/* An asm statement the C shim holds alone, whose text names the stack pointer: the shim's frame, not its function's, in silence (doc/core/SPEC.md
   §15.18). Refused by name, and so is an always_inline function with one, which gcc puts into its caller. The distance is 0 in gcc's object of this
   file, linked with object-asm-frame.main.c. Arbace's own, EPL-1.0. */
/* c2r-refused: frame_gap: asm, no C shim: a parameter of an aggregate type by value (the route's extern ABI, 817's M6); not outlined: the asm statement's text names %rsp, its function's frame */
/* c2r-refused: here: asm, no C shim: an always_inline function an asm statement of which names its frame; not outlined: the asm statement's text names %rsp, its function's frame */
/* c2r-printed: here_gap */
/* c2r-mutant: asm-outline-frame */
register unsigned long stack_now asm("rsp");
struct row { long at[9]; };

/* a struct by value: the function is the Rust's; an operand of x87's stack: the statement the shim's */
long frame_gap(struct row b)
{
	unsigned long r;
	double v = 2;
	__asm__ volatile("movq %%rsp, %0; fchs" : "=&r"(r), "+t"(v) : : "cc", "memory");
	return (long)(stack_now - r) + (long)v + 2 + b.at[1];
}

static inline __attribute__((__always_inline__)) unsigned long here(void)
{
	unsigned long r;
	double v = 2;
	__asm__ volatile("movq %%rsp, %0; fchs" : "=&r"(r), "+t"(v) : : "cc", "memory");
	return r;
}
long here_gap(void) { return (long)(stack_now - here()); }
