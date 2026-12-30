/* object-asm-macro.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
struct pair { int a, b; };
void copy(const int *, int *);
void swap_in(struct pair *, int);
int add(int), whole(int), step(void), noted(void);
int main(void)
{
	int from = 42, to = 0;
	struct pair s = { 1, 2 };
	copy(&from, &to);
	swap_in(&s, 9);
	printf("%d %d %d\n", to, s.a, s.b);
	printf("%d %d %d\n", add(10), step(), noted());
	printf("%x\n", whole(0x7fff));
	return 0;
}
