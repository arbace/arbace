#include <stdio.h>
/* the hosted harness of object-copy-own.c (doc/core/SPEC.md §15.42), the unit's memcpy by its address. Arbace's own, EPL-1.0. */
void *memcpy(void *, const void *, unsigned long);
int main(void)
{
	void *(*volatile copy)(void *, const void *, unsigned long) = memcpy;
	char d[24] = "";
	const char *s = "abcdefghijklmnopqrstuvw";
	for (int n = 0; n < 24; n += 5) {
		int same = copy(d, s, n) == d;
		printf("%d %d %s\n", n, same, d);
	}
	return 0;
}
