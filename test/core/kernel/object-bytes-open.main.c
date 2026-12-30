/* object-bytes-open.c's second unit and hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <setjmp.h>
#include <stdio.h>
typedef unsigned long size;
struct open { int h; char b[4]; char f[]; };
struct open other = { 1, "abc", "eleven byte" };
int clear_global(size), clear_part(size), clear_own(size), clear_late(size), clear_local(size), clear_static(size), clear_named(size), clear_other(size),
	clear_padded(size), clear_in(size), clear_middle(size), clear_last(size), clear_given(size), clear_few(size), clear_apart(size), clear_spaced(size), clear_designated(size);
void answers(size *);
static jmp_buf out;
void stop(size have, size want) { printf("stopped: %lu in %lu\n", want, have); longjmp(out, 1); }
#define TRY(e) do { if (!setjmp(out)) printf(#e ": %d\n", e); } while (0)
int main(void)
{
	size a[14];
	int i;
	answers(a);
	for (i = 0; i < 14; i++) printf("%ld ", (long)a[i]);
	printf("\n");
	TRY(clear_global(8)); TRY(clear_global(9)); TRY(clear_part(4)); TRY(clear_part(5)); TRY(clear_own(8)); TRY(clear_own(9));
	TRY(clear_late(8)); TRY(clear_late(9)); TRY(clear_local(8)); TRY(clear_local(9)); TRY(clear_static(8)); TRY(clear_static(9));
	TRY(clear_named(8)); TRY(clear_named(9)); TRY(clear_other(20)); TRY(clear_padded(3)); TRY(clear_padded(4));
	TRY(clear_in(8)); TRY(clear_in(9)); TRY(clear_middle(8)); TRY(clear_middle(9)); TRY(clear_last(8)); TRY(clear_last(9));
	TRY(clear_few(2)); TRY(clear_few(3)); TRY(clear_few(4)); TRY(clear_apart(6)); TRY(clear_apart(7)); TRY(clear_apart(8)); TRY(clear_given(13)); TRY(clear_given(14)); TRY(clear_given(15));
	TRY(clear_spaced(4)); TRY(clear_spaced(5)); TRY(clear_spaced(6)); TRY(clear_designated(3)); TRY(clear_designated(4));
	return 0;
}
