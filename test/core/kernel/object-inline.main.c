/* object-inline.c's second unit and hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
/* the definitions of what the other unit defines only inline */
unsigned long flags_now(void) { return 77; }
int twice(int a) { return a * 2 + 1000; }
int far_off(int a) { return a + 2000; }
int header_only(int a) { return a + 5000; }
int near_by(int a) { return a + 4000; }
int rounded(double x) { return (int)x + 3000; }

struct ops { unsigned long (*flags)(void); int (*twice)(int); };
extern const struct ops table;
unsigned long flags_called(void);
unsigned long (*flags_address(void))(void);
int twice_called(int);
int (*twice_address(void))(int);
int again(int), by_header(int), header_called(int), far_called(int), near_called(int), emitted(int), emitted_gnu(int), replaced(int), kept_called(int), rounded_called(double);
unsigned long here(void);
int main(void)
{
	unsigned long at = here() - (unsigned long)here;
	printf("flags: %lx %lu %d %d\n", flags_called(), flags_address()(), flags_address() == flags_now, table.flags == flags_now);
	printf("twice: %d %d %d\n", twice_called(4), twice_address()(4), twice_address() == twice);
	printf("far: %d %d\n", far_called(1), near_called(1));
	printf("emitted: %d %d %d %d\n", emitted(0), emitted_gnu(0), replaced(0), kept_called(0));
	printf("header: %d %d %d\n", by_header(0), again(0), header_called(0));
	printf("rounded: %d\n", rounded_called(2.75));
	printf("here: %d\n", at < 32);
	return 0;
}
