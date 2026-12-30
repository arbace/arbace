/* object-bytes-row.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <setjmp.h>
#include <stdio.h>
typedef unsigned long size;
struct shop;
extern struct shop corner;
int fixed(size), stack(size), kept(size), given(struct shop *, size);
void answers(size *);
static jmp_buf out;
void stop(size have, size want) { printf("stopped: %lu in %lu\n", want, have); longjmp(out, 1); }
void use(void *p) { __asm__ volatile("" : : "r"(p) : "memory"); }
#define TRY(e) do { if (!setjmp(out)) printf(#e ": %d\n", e); } while (0)
int main(void)
{
	size a[12];
	int i;
	answers(a);
	for (i = 0; i < 12; i++) printf("%ld ", (long)a[i]);
	printf("\n");
	TRY(fixed(20)); TRY(fixed(21)); TRY(stack(4)); TRY(stack(5)); TRY(kept(4)); TRY(kept(5)); TRY(given(&corner, 4)); TRY(given(&corner, 5));
	return 0;
}
