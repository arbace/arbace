/* object-asm-never.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
#include <stdlib.h>
extern __attribute__((__noreturn__)) void stop_here(int code);
void *there(void);
void *here(void);
void *cast(void);
void gone(int code);

void leave(int code) { printf("leave: %d\n", code); exit(0); }
__attribute__((__noreturn__)) void stop_there(int code) { printf("there: %d\n", code); stop_here(code); }

int main(void)
{
	printf("addresses: %d %d %d\n", there() == (void *)stop_there, here() == (void *)stop_here, cast() == (void *)stop_here);
	gone(41);
	return 1;
}
