/* GNU's global register variable of the stack pointer in an object (doc/core/SPEC.md §15.32): its value read, in an expression and around a call, as a
   pointer too; as an operand it says that the statement needs its function's frame, whatever the text shows.
   Judged against gcc's object of this file, linked with object-asm-stack.main.c. Arbace's own, EPL-1.0. */
/* c2r-text: "leaq 1({o0:r}), {o0:r}", o0 = inout(reg) c2r_a1 => c2r_o2, options(att_syntax)) */
/* c2r-no-text: c2r_asm_ */
/* c2r-no-text: c2r_stmt_ */
/* c2r-mutant: asm-sp */
/* c2r-mutant: asm-frame */
register unsigned long stack_now __asm__("rsp");

unsigned long now(void) { return stack_now; }
int within(unsigned long base, unsigned long size) { return stack_now - base < size; }
long down_to(const char *at) { return at - (char *)stack_now; }

void work(int *to);
int kept(void)
{
	unsigned long before = stack_now;
	int a = 1;
	work(&a);
	return a + (before == stack_now);
}

/* the read in a condition's second half and as an argument */
unsigned long pick(int a, unsigned long b) { return a && stack_now > b ? within(stack_now, 1) : 7; }

unsigned long framed(unsigned long a) { __asm__("leaq 1(%0), %0" : "+r"(a), "+r"(stack_now)); return a; }
