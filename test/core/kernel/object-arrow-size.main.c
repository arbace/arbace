/* object-arrow-size.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <setjmp.h>
#include <stdio.h>
typedef unsigned long size;
struct drawer { int papers; char label[40]; long key; };
int across(struct drawer *, size), own(size), top(size);
void parts(size *, struct drawer *);
static jmp_buf out;
void stop(size have, size want) { printf("stopped: %lu in %lu\n", want, have); longjmp(out, 1); }
#define TRY(e) do { if (!setjmp(out)) printf(#e ": %d\n", e); } while (0)
int main(void)
{
	static struct drawer d;
	size a[8];
	parts(a, &d);
	for (int i = 0; i < 8; i++) printf("%lu ", a[i]);
	printf("\n");
	TRY(across(&d, 5)); TRY(across(&d, 40)); TRY(d.label[39]);
	TRY(own(40)); TRY(own(200)); TRY(top(6)); TRY(top(11));
	return 0;
}
