/* object-case-nested.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
int in_if(int, int), in_loop(int), in_switch(int, int);
int main(void)
{
	printf("%d %d %d %d %d\n", in_if(3, 4), in_if(5, 4), in_if(7, 5), in_if(6, 4), in_if(9, 6));	/* 4 504 870 703 1012 */
	for (int n = 0; n < 16; n++) printf("%d ", in_loop(n));
	for (int a = 0; a < 3; a++) for (int b = 0; b < 5; b++) printf("%d ", in_switch(a, b));
	printf("\n");
	return 0;
}
