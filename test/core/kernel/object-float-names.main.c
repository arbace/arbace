/* object-float-names.c's harness: the weighbridge, and what the clerk makes of it. Arbace's own. */
#include <stdio.h>
#include <string.h>
double gross(int), net(int), scales(double);
float tare(int);
void weigh(void *into, int kind, int n)
{
	for (int i = 0; i < n; i++)
		if (kind) { float f = 1.5f * (i + 1); memcpy((char *)into + 4 * i, &f, 4); }
		else { double d = 40.25 / (i + 1); memcpy((char *)into + 8 * i, &d, 8); }
}
int main(void)
{
	printf("gross %.6f, net %.6f, tare %.3f\n", gross(3), net(2), tare(2));
	double first = scales(0.5), second = scales(-2);
	printf("scales %.4f %.4f\n", first, second);
	return 0;
}
