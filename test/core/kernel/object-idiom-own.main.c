#include <stdio.h>
/* the hosted harness of object-idiom-own.c (doc/core/SPEC.md §15.42), the unit's functions by their addresses. Arbace's own, EPL-1.0. */
typedef unsigned long size;
void *memset(void *, int, size), *memcpy(void *, const void *, size), *memmove(void *, const void *, size);
int memcmp(const void *, const void *, size);
size strlen(const char *);
int main(void)
{
	void *(*volatile set)(void *, int, size) = memset;
	void *(*volatile cpy)(void *, const void *, size) = memcpy, *(*volatile mov)(void *, const void *, size) = memmove;
	int (*volatile cmp)(const void *, const void *, size) = memcmp;
	size (*volatile len)(const char *) = strlen;
	char a[150], b[150];
	set(a, 'x', 149); a[149] = 0;
	set(a + 7, 'y', 5);
	cpy(b, a, 150);
	printf("%lu %d ", len(b), cmp(a, b, 150));
	mov(b + 3, b, 100); mov(b + 110, b + 112, 30);
	b[60] = 'z';
	printf("%lu %d %d %s\n", len(b), cmp(a, b, 150) < 0, cmp(b, a, 60) < 0, b);
	return 0;
}
