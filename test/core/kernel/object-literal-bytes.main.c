/* object-literal-bytes.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own. */
#include <stdio.h>
int counted(const char *s) { return -100 - *s; }
int painted(int), board(int), before(int);
int main(void)
{
	for (int i = 0; i < 10; i++) printf("%d %d %d\n", painted(i), board(i), before(i));	/* 6 7 1, 6 7 1, 11 2 1, 8 4 1, 1 2 1, 1 -1 1, 5 -1 -1, 11 -1 -1, 6 -1 -1, -1 -1 -1 */
	return 0;
}
