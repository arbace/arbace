/* object-bytes-arms.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
#include <string.h>
typedef unsigned long size;
struct seed { int kind; char latin[16]; char common[9]; int year; } spare;
struct bed { struct seed *first; struct seed own; int wet; };
int by_arms(struct seed *, int, size), by_writes(struct seed *, int, size), kept(struct seed *, int, size), three(struct seed *, int, int, size), objects(int, size), blocks(int, size), in_bed(struct bed *, int, size);
size behind(int);
void sizes(long *, struct seed *, struct seed *, char *, int);
int rain;
static char pool[2][256];
void *soil(size n) { return pool[n == 40]; }
void short_of(size room, size n) { printf("(%lu < %lu) ", room, n); }
void sow(void *to, size n) { memset(to, 's', n); }
int main(void)
{
	static const size ns[] = { 0, 5, 7, 8, 9, 10, 16, 17, 24, 25, 30 };
	struct seed s, t;
	struct bed b = { &s };
	long a[11];
	for (int k = 0; k < 5; k += 2)
		for (int i = 0; i < 11; i++) {
			size n = ns[i];
			printf("%d %d %d ", by_arms(&s, k, n), by_writes(&s, k, n), kept(&s, k + 1, n));
			printf("%d %d %d ", three(&s, k, i & 1, n), objects(k, n), blocks(k, n));
			printf("%d\n", in_bed(&b, k, n));
		}
	printf("%lu %lu\n", behind(0), behind(1));
	for (int k = 0; k < 2; k++) {
		sizes(a, &s, &t, (char *)a, k);
		for (int i = 0; i < 11; i++) printf("%ld ", a[i]);
		printf("\n");
	}
	return 0;
}
