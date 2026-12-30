/* object-literal-address.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
const char *bell_name(int i);
int bell_note(int i, int k), bell_cwt(int i), change(int row, int place);
unsigned int clapper(int k);
unsigned long length(void);

extern unsigned long motto;
const char *peal_text(void);
unsigned long peal_ring(void);

int main(void)
{
	for (int i = 0; i < 3; i++)
		printf("%s %d %d %d; ", bell_name(i) ? bell_name(i) : "-", bell_cwt(i), bell_note(i, 0), bell_note(i, 1));
	printf("change %d %d clapper %u %u %u length %lu\n", change(0, 2), change(1, 2), clapper(0), clapper(1), clapper(2), length());
	printf("%s %lu %s\n", peal_text(), peal_ring(), (const char *)motto);
	return 0;
}
