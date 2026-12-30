/* Our own writing: floats.c's other side. */
#include <stdio.h>
extern double row[3]; extern struct both { char c; float f; double d; } both;
const double *one_of(int); const float *half_of(int);
int main(void)
{
	printf("%a %a %a %a\n", *one_of(1), *one_of(2), *one_of(0), *half_of(0));
	printf("%a %a %c %a %a\n", row[1], row[2], both.c, both.f, both.d);
	for (int i = 1; i < 5; i++) printf("%a ", *half_of(i));
	putchar(10);
	return 0;
}
