/* Beside object-bytes-run.c. */
#include <stdio.h>
typedef unsigned long size;
static char pool[4096] __attribute__((aligned(16)));
void *fetch(size n) { return pool; } void *fetch_rows(size n, size each) { return pool; } void *fetch_int(int kind, int n) { return pool; } void *grow(void *old, size n) { return pool; }
void *any(size n) { return pool; } void note(void *p, size n) { }
long plain(size), fixed(void), unsaid(size), still_static(size), changed(size), counted_up(size), rows(size, size), rows_of(size), from_int(int), larger(void *, size), stepped(size), stepped_by(size, long);
long there_and_back(size, int), goods(size), label(size, size), seal(size), third(size, size), kept_label(size, size), walked(size, int), not_null(size), out_of_two(size), null_first(size), one_unknown(size), null_else(size);
long swapped(size), again_and_again(size), taken(size), as_a_macro(size), guarded(size, size), in_tray(size), from_inside(size, int), back(size, int), part_of(int), part_through(int, size), over_parts(size, int, size);
int main(void)
{
	printf("%ld %ld %ld %ld %ld %ld\n", plain(40), fixed(), unsaid(40), still_static(40), changed(40), counted_up(40));
	printf("%ld %ld %ld %ld %ld %ld\n", rows(5, 7), rows(5, (1ul << 62) + 1), rows_of(5), from_int(40), from_int(-3), larger(pool, 21));
	printf("%ld %ld %ld %ld %ld %ld\n", stepped(40), stepped(5), stepped_by(40, 3), stepped_by(40, -3), there_and_back(40, 3), goods(9));
	printf("%ld %ld %ld %ld %ld %ld\n", label(40, 5), label(10, 1), seal(40), seal(3), third(80, 2), kept_label(40, 1));
	printf("%ld %ld %ld %ld %ld %ld\n", walked(40, 3), walked(40, 50), not_null(40), out_of_two(4), out_of_two(40), null_first(40));
	printf("%ld %ld %ld %ld %ld %ld\n", one_unknown(4), one_unknown(40), null_else(4), null_else(40), swapped(40), again_and_again(40));
	printf("%ld %ld %ld %ld %ld %ld\n", taken(40), as_a_macro(40), as_a_macro(4), guarded(40, 40), guarded(40, 41), in_tray(5));
	printf("%ld %ld %ld %ld %ld %ld %ld\n", from_inside(40, 5), back(1, 1), back(1, 2), back(1, -1), part_of(5), part_through(5, 12), over_parts(40, 1, 12));
	return 0;
}
