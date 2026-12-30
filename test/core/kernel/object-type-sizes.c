/* What C evaluates in a type's name: the sizes of a cast's, a compound literal's and a va_arg's variably modified type, each time and before the
   operation, and a _Float32 through `...`, which no promotion makes a double (doc/core/SPEC.md §15.72).
   Judged against gcc's object of this file, linked with object-type-sizes.main.c. Arbace's own, EPL-1.0. */
/* c2r-mutant: type-sizes */
/* c2r-mutant: va-float32 */
typedef __builtin_va_list list;
int asked;
int ask(int n) { asked = asked * 10 + n; return n; }
int cast_steps(void *p) { int n = 2; void *q = (int (*)[++n])p; return n * 10 + (p == q); }
int cast_void(void *p) { int n = 0; (void)(char (*)[n += 3])p; (char (*)[n += 4])p; return n; }
int cast_typeof(void *p) { int n = 0; return (p == (typeof (long (*)[++n]))p) + n * 10; }
int cast_calls(void *p) { asked = 0; void *q = (int (*)[ask(1)][ask(2)])p; return asked + (q != p) * 100; }
int cast_loop(void *p, int times) { int n = 0; while (times-- > 0) p = (int (*)[++n])p; return n + (p == 0) * 100; }
int cast_unasked(void *p) { int n = 5; return (int)sizeof ((int (*)[++n])p) + n; }
int literal_steps(void *p) { int n = 2; void *q = (int (*)[++n]){ p }; return n * 10 + (p == q); }
int literal_void(void *p) { int n = 2; (void)(int (*)[++n]){ p }; (int (*)[n++]){ p }; return n; }
int literal_order(void *p) { int n = 2, seen = 0; void *q = (int (*)[++n]){ (seen = n, p) }; return seen * 10 + (q == p); }
int argument_steps(int n, ...)
{
	list l;
	__builtin_va_start(l, n);
	void *a = __builtin_va_arg(l, typeof (int (*)[++n]));
	void *b = __builtin_va_arg(l, typeof (int (*)[n += 2]));
	int last = __builtin_va_arg(l, int);
	__builtin_va_end(l);
	return n * 100 + last + (a != b) * 1000;
}
int argument_caller(void *p) { return argument_steps(0, p, p, 42); }
double narrow_sum(int n, ...)
{
	double sum = 0;
	list l;
	__builtin_va_start(l, n);
	while (n-- > 0) {
		sum = sum * 2 + __builtin_va_arg(l, _Float32);
		sum += __builtin_va_arg(l, int);
		sum += __builtin_va_arg(l, double);
	}
	__builtin_va_end(l);
	return sum;
}
double narrow_caller(_Float32 x, float y) { return narrow_sum(3, x, 1, y, x * 2, 2, (double)y, 0.375f32, 3, 0.5f); }
double narrow_through(double (*f)(int, ...), _Float32 *x, float y) { return f(1, *x, -4, y); }
double narrow_many(_Float32 x) { return narrow_sum(5, x, 1, 1.0, x, 2, 2.0, x, 3, 3.0, x, 4, 4.0, x, 5, 5.0); }
