/* The clobber "redzone" (gcc 15): the statement writes below the stack pointer though its text, a macro's name, does not show it, so rustc may not be
   told `nostack` (doc/core/SPEC.md §15.32, 9). Judged against gcc's object of this file, linked with object-asm-redzone.main.c. Arbace's own, EPL-1.0. */
/* c2r-text: , options(att_syntax)) */
/* c2r-no-text: nostack */
/* c2r-mutant: asm-redzone */
__asm__(".macro keep_and_drop\n pushq $-1\n pushq $-1\n pushq $-1\n pushq $-1\n addq $32, %rsp\n.endm");

long leaf(long a, long i)
{
	volatile long v[4] = {a, a + 1, a + 2, a + 3};
	__asm__ volatile("keep_and_drop # %0" : : "r"(a) : "cc", "memory", "redzone");
	return v[i & 3] + v[0];
}
