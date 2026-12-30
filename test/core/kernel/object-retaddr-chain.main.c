/* object-retaddr-chain.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
void *above(void);
int above_is(void *, int), stands(const void *, const char *), stairs(long);
int main(void);
void step(long *foot) { *foot += 1; }
__attribute__((__noinline__, __noclone__)) static int asks(int n)
{
	void *mine = __builtin_frame_address(0);
	int r = (above() == mine) * 1000;
	r += above_is(mine, 2000) + above_is(&r, 300);
	r += stands(mine, (const char *)main) * 100 + stands(&r, (const char *)main) * 10;
	return r + n;
}
/* the frame of whoever calls stairs is above, near or not; it has one, for it asks for it */
__attribute__((__noinline__, __noclone__)) static int climb(void)
{
	int r = above_is(__builtin_frame_address(0), 1);
	r = r * 10 + stairs(-9);
	r = r * 10 + stairs(-1);
	r = r * 10 + stairs(4000);
	return r * 10 + stairs(1 << 20);
}
int main(void)
{
	printf("%d %d\n", asks(3), asks(4));	/* 3013 3014 */
	printf("%d\n", climb());	/* 14455 */
	return 0;
}
