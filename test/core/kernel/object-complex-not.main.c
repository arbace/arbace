/* object-complex-not.c's harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
extern int printf(const char *, ...);
int none(double x, double y);
int some(double x, double y);
int steps(int x, int y);
int main(void)
{
	static const double v[] = { 0.0, -0.0, 1.5, __builtin_nan("") };
	for (int i = 0; i < 4; i++)
		for (int j = 0; j < 4; j++)
			printf("%d%d ", none(v[i], v[j]), some(v[i], v[j]));
	printf("\n%d %d %d %d\n", steps(0, 0), steps(0, 1), steps(-1, 0), steps(-2, 0));
	return 0;
}
