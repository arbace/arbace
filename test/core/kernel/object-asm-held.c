/* Asm statements the C shim holds, whole in their function or alone, whose text names an internal object the C itself never names (doc/core/SPEC.md
   §15.34): the shim's, the Rust reading it through its alias; held by the Rust its symbol would be no name of the C's.
   Judged against gcc's object of this file, linked with object-asm-held.main.c. Arbace's own, EPL-1.0. */
/* c2r-text: c2r_stmt_ */
/* c2r-mutant: asm-text-held */
static int whole __attribute__((__used__)) = 1;
static int alone __attribute__((__used__)) = 5;
struct row { long at[9]; };

/* an operand of x87's stack: no asm! of c2r's. The function is the shim's */
int bump(double v)
{
	int r = 0;
	__asm__("incl whole(%%rip); movl whole(%%rip), %0; fchs" : "=&r"(r), "+t"(v) : : "cc", "memory");
	return r + (int)v;
}
int whole_now(void) { return whole; }

/* a struct by value: the function is the Rust's, the statement the shim's */
long bump_row(struct row b)
{
	int r = 0;
	double v = 2;
	b.at[1]++;
	__asm__("incl alone(%%rip); movl alone(%%rip), %0; fchs" : "=&r"(r), "+t"(v) : : "cc", "memory");
	r += alone * 10;
	return r + (int)v + b.at[1] * 1000;
}
