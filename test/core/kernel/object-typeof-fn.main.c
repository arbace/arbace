#include <stdio.h>
#include <string.h>
/* the hosted harness of object-typeof-fn.c (doc/core/SPEC.md §15.38). Arbace's own, EPL-1.0. */
int twin(int a, long b) { return a * 2 + (int)b; }
int triplet(int a, long b) { return a * 3 + (int)b; }
int valued(int a, long b) { return a * 100 + (int)b; }
int length(const char *s) { return (int)strlen(s); }
int by_rust(int), by_shim(int), through(int), room(unsigned), by_value(int);
int main(void)
{
	printf("%d %d %d\n", by_rust(5), by_shim(6), through(7));
	printf("%d %d\n", room(1000), by_value(3));
	return 0;
}
