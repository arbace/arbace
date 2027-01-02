/* object-fill-byte.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own. */
#include <stdio.h>
void known(unsigned char *), held(unsigned char *, double), held_short(unsigned char *, float), held_long(unsigned char *, int);
int left(unsigned char *, int);
int main(void)
{
	static const int with[] = { -3, 0, 200, 32767, 32768, 70000, -40000, 16777215 };
	unsigned char a[24];
	known(a);
	printf("%d %d %d %d %d %d\n", a[0], a[7], a[8], a[15], a[16], a[23]);
	for (int i = 0; i < 8; i++) {
		held(a, with[i]); held_short(a + 8, with[i]); held_long(a + 16, with[i]);
		printf("%d %d %d %d %d %d", a[0], a[7], a[8], a[15], a[16], a[23]);
		printf(" %d\n", left(a, with[i]));
	}
	return 0;
}
