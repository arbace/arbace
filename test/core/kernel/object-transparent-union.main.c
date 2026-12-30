#include <stdio.h>
/* the hosted harness of object-transparent-union.c (doc/core/SPEC.md §15.39). Arbace's own, EPL-1.0. */
typedef union { int *one; long *other; const char *text; } either __attribute__((transparent_union));
int take(either), give(int *), give_long(long *), give_void(void *), give_none(void), give_text(void), whole(int *);
int through(int (*)(either), int *);
int as_int(int);
float as_float(float);
void *as_ptr(void *);
int outside(either a, int which) { return which == 1 ? (int)*a.other * 2 : a.text[1]; }
int main(void)
{
	int i = 7;
	long l = 40;
	printf("%d %d %d %d %d\n", take(&i), give(&i), give_long(&l), give_void(&i), give_none());
	printf("%d %d %d\n", give_text(), whole(&i), through(take, &i));
	printf("%d %.2f %d\n", as_int(-5), as_float(1.25f), as_ptr(&i) == (void *)&i);
	return 0;
}
