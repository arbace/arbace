/* Our own writing: typeof-const.c's other side. */
#include <stdio.h>
int over(unsigned long), both(unsigned long);
int main(void)
{
	printf("%d %d %d %d\n", over(255), over(256), both(65535), both(65536));
	return 0;
}
