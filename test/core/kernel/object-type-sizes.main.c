/* object-type-sizes.c's harness. Arbace's own, EPL-1.0. */
int printf(const char *, ...);
int cast_steps(void *), cast_void(void *), cast_typeof(void *), cast_calls(void *), cast_loop(void *, int), cast_unasked(void *);
int literal_steps(void *), literal_void(void *), literal_order(void *), argument_steps(int, ...), argument_caller(void *);
double narrow_sum(int, ...), narrow_caller(_Float32, float), narrow_through(double (*)(int, ...), _Float32 *, float), narrow_many(_Float32);
static double own(int n, ...)
{
	__builtin_va_list l;
	__builtin_va_start(l, n);
	_Float32 x = __builtin_va_arg(l, _Float32);
	int i = __builtin_va_arg(l, int);
	double y = __builtin_va_arg(l, double);
	__builtin_va_end(l);
	return x * 100 + i * 10 + y;
}
int main(void)
{
	int cells[64];
	_Float32 x = 1.25f32;
	printf("%d %d %d %d %d %d\n", cast_steps(cells), cast_void(cells), cast_typeof(cells), cast_calls(cells), cast_loop(cells, 4), cast_unasked(cells));
	printf("%d %d %d\n", literal_steps(cells), literal_void(cells), literal_order(cells));
	printf("%d %d\n", argument_steps(4, cells, cells, 7), argument_caller(cells));
	printf("%g %g %g %g %g\n", narrow_sum(1, 2.5f32, 3, 0.25), narrow_caller(x, 1.5f), narrow_through(own, &x, 0.5f), narrow_through(narrow_sum, &x, 0.5f), narrow_many(x));
	return 0;
}
