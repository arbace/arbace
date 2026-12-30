/* object-asm-frame.c's harness. Arbace's own, EPL-1.0. */
#include <stdio.h>
struct row { long at[9]; };
long frame_gap(struct row b);
long here_gap(void);
int main(void)
{
	struct row b = {{0, 3}};
	printf("%ld %ld\n", frame_gap(b), here_gap());
	return 0;
}
