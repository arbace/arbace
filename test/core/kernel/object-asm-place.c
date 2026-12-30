/* An asm statement the C shim holds alone stands in its function's section, with what keeps gcc from adding to it (doc/core/SPEC.md §15.18): a
   kernel's uninstrumented code calls nothing outside its section. Each statement gives its own address; the harness asks which section it lies in.
   Judged against gcc's object of this file, linked with object-asm-place.main.c. Arbace's own, EPL-1.0. */
/* c2r-text: c2r_stmt_ */
/* c2r-mutant: asm-outline-section */
struct row { long at[9]; };

__attribute__((__noinline__, __no_instrument_function__, __section__("quiet_text"))) unsigned long quiet(struct row b)
{
	unsigned long r;
	double v = b.at[1];
	__asm__ volatile("leaq 0f(%%rip), %0; 0: fchs" : "=&r"(r), "+t"(v) : : "cc", "memory");
	return r;
}
unsigned long plain(struct row b)
{
	unsigned long r;
	double v = b.at[1];
	__asm__ volatile("leaq 0f(%%rip), %0; 0: fchs" : "=&r"(r), "+t"(v) : : "cc", "memory");
	return r;
}
