#include <stdio.h>
/* the hosted harness of object-idiom-call.c (doc/core/SPEC.md §15.42). Arbace's own, EPL-1.0. */
int memcmp(const void *, const void *, unsigned long);
int main(void)
{
	int (*volatile cmp)(const void *, const void *, unsigned long) = memcmp;
	printf("%d %d\n", cmp("abc", "abd", 3), cmp("abc", "abd", 2));
	return 0;
}
