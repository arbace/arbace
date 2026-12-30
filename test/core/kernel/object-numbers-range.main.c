/* object-numbers-range.c's harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
typedef unsigned long size;
static int asked;
int ask(int n) { asked++; return n; }
/* every byte written, and a number that says how many */
int fill(void *box, size n) { char *at = box; for (size i = 0; i < n; i++) at[i] = i % 5; return n * 2 + 1; }
char *shed(size bytes) { static char all[512]; return bytes > sizeof all ? 0 : all; }
int boarded(int), lighted(size), punched(unsigned), late(int), seated(size, unsigned), coupled(size, size), heated(int), hopped(size), uphill(void), downhill(void), terminus(void);
long ticketed(int, size), sanded(size); unsigned timetable(void);
int main(void)
{
	static const int some[] = { -40, -1, 0, 1, 5, 11, 12, 13, 21, 23, 24, 25, 26, 27, 28, 29, 40, 43, 44, 45, 47, 48, 49, 96, 250, 251, 777 };
	for (unsigned i = 0; i < sizeof some / sizeof *some; i++) {
		const int n = some[i];
		printf("%d: %d %d %d %d %d %d", n, boarded(n), lighted(n), punched(n), late(n), heated(n), hopped(n));
		for (int day = 0; day < 3; day++) printf(" | %ld %d %d", ticketed(day, n), seated(n, day * 4), coupled(n, day * 7));
		printf(" | %ld\n", sanded(n < 0 ? 600 - n : n));
	}
	printf("%u %d %d %d, asked %d\n", timetable(), uphill(), downhill(), terminus(), asked);
	return 0;
}
