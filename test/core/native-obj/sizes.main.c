/* Our own writing: sizes.c's other side. */
#include <stdio.h>
#include <string.h>
typedef unsigned long ul;
int spilled; static char heap[64];
char *whence(void) { return heap; }
ul plain(ul), later(ul), member(ul), unknown(ul), local(ul), least(char *);
extern char big[40]; extern struct { char owner[12]; int id; } badge;
int main(void)
{
	const ul ns[] = { 0, 3, 9, 10, 11, 12, 13, 40, 41, 60 };
	for (int i = 0; i < 10; i++) {
		ul n = ns[i];
		printf("%lu: %lu %lu %lu", n, plain(n), later(n), member(n)); printf(" %lu %lu", unknown(n), local(n));
		printf(" spilled %d id %d heap %zu big %.40s\n", spilled, badge.id, strlen(heap), big);
	}
	printf("%lu\n", least(big));
	return 0;
}
