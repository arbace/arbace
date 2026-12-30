#include <stdio.h>
int quiet(int), warned(int), loud(int), both_ways(int);
int trap(int a) { printf("trap %d\n", a); return a * 2; }
int other(int a) { return a + 100; }
int main(void)
{
	int i;
	/* (one call a statement: C leaves the order open in which the arguments of one print) */
	for (i = 2; i < 8; i++) { printf("quiet %d\n", quiet(i)); printf("warned %d\n", warned(i)); printf("loud %d\n", loud(i)); }
	printf("both %d\n", both_ways(6));
	return 0;
}
