/* object-asm-goto-cleanup.c's hosted harness: c2r refuses the unit by name; its mutant prints it, and runs the handler on the jump, where gcc runs
   none (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
int leaves(int);
void unlock(int *lock) { printf("unlock %d\n", *lock); }
int main(void)
{
	printf("%d\n", leaves(3));	/* unlock 8, 3 */
	printf("%d\n", leaves(0));	/* 0 alone */
	return 0;
}
