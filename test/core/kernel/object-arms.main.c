/* object-arms.c's second unit and hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
long added(long, long), twice(long), picked(int, char, short), inner(int);
const char *mode(void);
int operands(int), loops(int), first(int), done(int), entered(int), left(int), kept(int), expected(int), weighed(int), promoted(void), beyond(void), alone(void), greatest(void);
int seen(int n) { printf("seen %d\n", n); return n; }
int main(void)
{
	printf("%ld %ld %s\n", added(3, 7), twice(9), mode());
	printf("%ld %ld %ld\n", picked(1, 2, 3), inner(1), inner(3));
	printf("%d %d %d\n", operands(1), operands(0), operands(7));
	printf("%d %d %d\n", loops(4), first(5), done(6));
	for (int i = 0; i < 10; i++) printf("%d ", entered(i));
	printf("%d\n", left(3));
	printf("%d %d %d %d\n", kept(4), expected(5), weighed(0), weighed(5));
	printf("%d %d %d %d\n", promoted(), beyond(), alone(), greatest());
	return 0;
}
