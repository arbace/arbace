/* object-leave-shared.c's hosted harness, which defines the two functions that have no symbol there (core-kernel c2r-objects-judge).
   Arbace's own, EPL-1.0. */
#include <stdio.h>
struct outer { int a; };
extern struct outer left_out, *seen;
extern int steps[3];
int mixed(int), use(void);
int common(int a) { return a * 2; }
int gnu(int a) { return a * 3; }
int (*common_at(void))(int), (*gnu_at(void))(int);
int main(void)
{
	printf("%d %d\n", mixed(0), use());
	printf("%d %d\n", mixed(0), use());
	printf("%d %d %d %d\n", left_out.a, seen == &left_out, common_at() == common, gnu_at() == gnu);
	return 0;
}
