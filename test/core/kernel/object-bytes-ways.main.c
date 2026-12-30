/* object-bytes-ways.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
#include <string.h>
typedef unsigned long size;
int alike(int, size), one_longer(int, size);
void sizes(long *, char *, void *);
int counting, other;
static char hall[2][1200];
void *room(size n) { printf("[%lu]", n); return hall[0]; }
void *niche(int wall, size n) { printf("[%d: %lu]", wall, n); return hall[1]; }
void *plain(size n) { return hall[1]; }
void floor_has(int books, size broad) { printf("(%d of %lu on the floor)", books, broad); }
void fill(void *to, size n) { memset(to, 'b', n); }
int main(void)
{
	long a[11];
	char label[24];
	for (int k = 0; k < 6; k++) {
		counting = k & 1; other = k >> 1 & 1;
		printf("%d ", alike(28 + 4 * k, 27 + k)); printf("%d %d\n", one_longer(10 * k, 24), counting);
	}
	counting = other = 1;
	sizes(a, label, label);
	for (int i = 0; i < 11; i++) printf("%ld ", a[i]);
	printf("\n");
	return 0;
}
