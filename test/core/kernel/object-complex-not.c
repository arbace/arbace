/* `!` of a complex value: 1 where both its parts are 0 (C17 6.5.3.3p5, `0 == E`), as a value and as a condition (doc/core/SPEC.md §15.63).
   Arbace's own, EPL-1.0. */
/* c2r-mutant: cplx-not */
static _Complex double held(double x, double y)
{
	_Complex double z = x;
	__imag__ z = y;
	return z;
}
int none(double x, double y) { return !held(x, y); }
int some(double x, double y) { return !!held(x, y); }
int steps(int x, int y)
{
	_Complex int g = x;
	int n = 0;
	__imag__ g = y;
	while (!g || n < 2) {
		n++;
		g += 1;
	}
	return !g ? -n : n;
}
