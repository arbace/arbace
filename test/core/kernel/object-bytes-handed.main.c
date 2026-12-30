/* Beside object-bytes-handed.c. */
#include <stdio.h>
typedef unsigned long size;
static char pool[4096];
void *fetch(size n) { return pool; } void *any(size n) { return pool; } void note(void *p, size n) { }
long direct(size, size), label(size, size), goods(size, size), twice(size, size), unknown(size, size), more(size, size), said(size, size), clean(size, size), untested(size, size), checked(size, size), part_on(size, size), rest_on(size, size), back_local(int, size), back_block(size, int, size), back_rack(void), round_rack(void), round_block(size), own_coat(size), made_coat(size, size), same_rack(size, size), swapped(size, int), swapped_too(size, int); int back_moved(size, int);
int main(void)
{
	printf("%ld %ld %ld %ld %ld %ld\n", direct(40, 40), direct(40, 41), label(40, 12), label(40, 13), label(10, 7), label(10, 6));
	printf("%ld %ld %ld %ld %ld %ld\n", goods(9, 9), goods(9, 10), twice(9, 8), twice(9, 9), twice(9, 10), unknown(9, 10));
	printf("%ld %ld %ld %ld %ld %ld\n", more(4, 12), more(4, 13), said(4, 5), clean(6, 6), clean(6, 7), untested(6, 7));
	printf("%ld %ld %ld\n", checked(6, 11), checked(6, 12), checked(2000, 1));
	printf("%ld %ld %ld %ld\n", part_on(1, 12), part_on(1, 13), rest_on(9, 7), rest_on(9, 8));
	printf("%ld %ld %ld %ld %ld\n", back_local(2, 15), back_local(2, 16), back_local(3, 16), back_local(3, 17), back_local(-1, 13));
	printf("%ld %ld %ld %ld\n", back_block(12, 5, 11), back_block(12, 5, 12), back_block(12, 6, 13), back_rack());
	printf("%ld %ld %ld %ld %ld %ld\n", round_rack(), round_block(30), own_coat(3), own_coat(25), made_coat(24, 3), made_coat(40, 3));
	printf("%ld\n", same_rack(9, 3));
	printf("%ld %ld\n", swapped(9, 3), swapped_too(11, 2));
	printf("%d %d\n", back_moved(40, 2), back_moved(40, -8));
	return 0;
}
