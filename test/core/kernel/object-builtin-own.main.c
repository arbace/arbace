/* object-builtin-own.c's hosted harness (core-kernel c2r-objects-judge): the unit's functions by their addresses, as a call by name is gcc's own to compute. Arbace's own. */
#include <stdio.h>
int abs(int), isascii(int), toascii(int), apart(int, double);
long labs(long);
double fabs(double), copysign(double, double);
float fabsf(float);
extern int counted;
int main(void)
{
	int (*volatile whole)(int) = abs, (*volatile ascii)(int) = isascii, (*volatile low)(int) = toascii;
	long (*volatile wide)(long) = labs;
	double (*volatile real)(double) = fabs, (*volatile sign)(double, double) = copysign;
	float (*volatile less)(float) = fabsf;
	static const int with[] = { -70001, -1, 0, 65, 127, 128, 300 };
	for (int i = 0; i < 7; i++) {
		int n = with[i];
		printf("%d %ld %g %g %g %d %d", whole(n), wide(n * 100000l), real(n - 0.5), less(-n), sign(2.5, n - 0.5), ascii(n), low(n));
		printf(" %d %d\n", apart(n, n - 0.5), counted);
	}
	printf("%g %g\n", 1 / real(-0.0), 1 / sign(0.0, -0.0));
	return 0;
}
