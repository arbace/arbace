/* Our own writing: marked.c's other side. */
#include <stdio.h>
extern int plain(int), lamp(const unsigned char *, int);
extern int (*const ask)(int);
int leaf(int n) { return n % 7; }
int main(void)
{
	printf("%d %d %d\n", plain(4), ask(5), ask == plain);
	printf("%d %d %d\n", lamp((const unsigned char *)".", 9), lamp((const unsigned char *)"`abc`a.", 9), lamp((const unsigned char *)"``bbaaa.", -4));
	return 0;
}
