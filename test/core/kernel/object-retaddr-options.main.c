/* object-retaddr-options.c's hosted harness (core-kernel c2r-objects-judge): its own code is compiled without the options. Arbace's own, EPL-1.0. */
#include <stdio.h>
#include <string.h>
void *caller(int a);
void *frame(int a);
long six(long a, long b, long c, long d, long e, long f);
int thunked;
__asm__(".pushsection .text\n.globl __x86_return_thunk\n.type __x86_return_thunk, @function\n"
	"__x86_return_thunk:\n\tincl thunked(%rip)\n\tret\n.size __x86_return_thunk, . - __x86_return_thunk\n.popsection\n");
static int entry(const void *f) { unsigned w; memcpy(&w, f, 4); return w == 0xfa1e0ff3; }

int main(void)
{
	int n;
	printf("entries: %d %d %d\n", entry((void *)caller), entry((void *)frame), entry((void *)six));
	printf("caller: %d\n", caller(1) != 0);
	n = thunked; printf("frame: %d", frame(1) != 0); printf(" through the thunk: %d\n", thunked > n);
	n = thunked; printf("six: %ld", six(1, 2, 3, 4, 5, 6)); printf(" through the thunk: %d\n", thunked > n);
	return 0;
}
