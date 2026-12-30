/* An asm goto that leaves the scope of an object with a cleanup: gcc 15.2.0 runs no handler on that way, where a `goto` runs it, and clang refuses
   the program; a Rust guard's drop would run it. Refused by name (doc/core/SPEC.md §15.34). Arbace's own, EPL-1.0. */
/* c2r-refused: an asm goto to out out of the scope of an object with a cleanup */
/* c2r-mutant: asm-goto-exit */
void unlock(int *lock);
int leaves(int v)
{
	{
		int held __attribute__((__cleanup__(unlock))) = 7;
		__asm__ goto("testl %0, %0; jz %l1" : : "r"(v) : "cc" : out);
		held++;
	}
out:
	return v;
}
