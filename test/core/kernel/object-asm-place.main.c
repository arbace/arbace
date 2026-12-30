/* object-asm-place.c's harness. Arbace's own, EPL-1.0. */
#include <stdio.h>
struct row { long at[9]; };
unsigned long quiet(struct row b);
unsigned long plain(struct row b);
extern char __start_quiet_text[], __stop_quiet_text[];
static int in(unsigned long p) { return p >= (unsigned long)__start_quiet_text && p < (unsigned long)__stop_quiet_text; }
int main(void)
{
	struct row b = {{0, 3}};
	printf("%d %d\n", in(quiet(b)), in(plain(b)));
	return 0;
}
