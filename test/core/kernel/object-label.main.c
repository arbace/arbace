/* object-label.c's second unit and hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <setjmp.h>
#include <stdio.h>
/* the symbols */
int depth(const int *gauge, int hour) { return hour < 0 ? -1000 + hour : gauge[hour % 12]; }
long tide(const int *gauge, int from, int hours) { long sum = 0; while (hours-- > 0) sum += gauge[(from + hours) % 12]; return sum; }
int same(int a) { return a + 1; }
int hidden_count = 40;
int itself(int a) { return a - 1; }
void turned(int hour) { printf("turned %d\n", hour); }
static jmp_buf out;
void no_such_hour(int hour) { printf("no hour %d\n", hour); longjmp(out, 1); }

int depth_called(const int *, int), depth_plain(const int *, int);
int (*depth_address(void))(const int *, int), (*true_address(void))(const int *, int);
extern int (*const depth_table[2])(const int *, int);
long tide_called(const int *, int, int);
int same_int(int), own(int), own_called(int), count(void), itself_called(int);
unsigned same_unsigned(unsigned);
int main(void)
{
	static const int gauge[12] = { 31, 28, 22, 14, 7, 3, 2, 5, 11, 19, 26, 30 };
	for (int hour = -13; hour < 14; hour += 4) printf("depth: %d %d\n", depth_called(gauge, hour), depth_plain(gauge, hour));
	printf("addresses: %d %d %d %d\n", depth_address() == depth, true_address() == depth, depth_table[0] == depth, depth_table[1] == depth);
	printf("tide: %ld\n", tide_called(gauge, 3, 5));
	printf("tide: %ld\n", tide_called(gauge, 9, 4));
	printf("tide: %ld\n", tide_called(gauge, 6, 6));
	for (volatile int from = 23; from < 26; from++)
		if (!setjmp(out)) printf("tide: %ld\n", tide_called(gauge, from, 2));
	printf("same: %d %u\n", same_int(5), same_unsigned(0xfffffff0u));
	printf("own: %d %d\n", own(5), own_called(5));
	printf("object: %d", count());
	printf(" %d", count());
	printf(" %d\n", hidden_count);
	printf("itself: %d\n", itself_called(5));
	return 0;
}
