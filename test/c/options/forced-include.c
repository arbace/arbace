/* kpp-1226: a program whose types, macros and a function come by -include alone. Arbace's own, EPL-1.0. */
int printf(const char *, ...);
int count = 4;
int main(void)
{
	pair p = { 7, scaled(count) };
	printf("%d %ld %d %d\n", p.a, p.b, SCALE, IN_DEPTH);
	return 0;
}
