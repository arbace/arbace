/* object-bytes-fixed.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <setjmp.h>
#include <stdio.h>
typedef unsigned long size;
int past_text(size), in_text(size), own_type(size), by_local(size), second(size);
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
	TRY(past_text(0)); TRY(past_text(1)); TRY(in_text(5)); TRY(in_text(6)); TRY(own_type(5)); TRY(own_type(6));
	TRY(by_local(5)); TRY(by_local(6)); TRY(second(80)); TRY(second(200));
	return 0;
}
