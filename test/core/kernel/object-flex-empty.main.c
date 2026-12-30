/* object-flex-empty.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
extern const char __start_rails[], __stop_rails[];
int stops(int), ride(int), ring_at(int);
const char *of(int);
int main(void)
{
	for (int i = 0; i < 5; i++) printf("%s %d %d\n", of(i), stops(i), ride(i));	/* shuttle 1 41, harbour 2 73, closed 0 0, night 0 0, ring 3 124 */
	printf("%d %d %d\n", ring_at(0), ring_at(3), ring_at(4));	/* 52 32 42 */
	printf("%d\n", (int)(__stop_rails - __start_rails));	/* 5 names and 2 + 4 + 1 + 3 + 4 stops */
	return 0;
}
