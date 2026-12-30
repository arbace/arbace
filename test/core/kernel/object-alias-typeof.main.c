/* object-alias-typeof.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
long border(int w, short h) { return 2L * (w + h); }
long area(int, short), area_plain(int, short), surface(int, short), room(int);
unsigned halved(unsigned), halved_weak(unsigned), kept(unsigned), walk(unsigned);
int top_of(int, ...), most(int), same(void);
int main(void)
{
	printf("%ld %ld %ld %ld\n", area(4, 5), area_plain(6, -2), surface(7, 3), room(5));
	printf("%u %u %u %u\n", halved(9), halved_weak(21), kept(1), walk(60));
	printf("%d %d %d %d\n", top_of(2, 3, 11), most(9), most(-3), same());
	return 0;
}
