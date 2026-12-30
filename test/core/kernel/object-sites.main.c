/* object-sites.c's second unit and hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <setjmp.h>
#include <stdio.h>
typedef unsigned long size;
struct part { size n; char b[8]; };
size known(void), running(size), nowhere(size), loaded(const struct part *), given(int), bits(size), own(size), armed(void), after_return(int), after_stop(int), after_else(int), aparts(size);
static jmp_buf out;
void stop(size have, size want) { printf("stopped: %lu in %lu\n", want, have); longjmp(out, 1); }
size give(int k) { return k; }
#define TRY(e) do { if (!setjmp(out)) printf(#e ": %lu\n", (size)(e)); } while (0)
int main(void)
{
	struct part eight = { 8 }, nine = { 9 };
	TRY(known());
	TRY(running(8)); TRY(running(9));
	TRY(nowhere(1000));
	TRY(loaded(&eight)); TRY(loaded(&nine));
	TRY(given(7)); TRY(given(8));
	TRY(bits(0x31)); TRY(own(9)); TRY(armed()); TRY(after_return(0)); TRY(after_stop(4)); TRY(after_else(5)); TRY(aparts(20));
	return 0;
}
