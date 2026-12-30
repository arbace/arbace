/* object-const-p-two.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
void said(long what) { printf(" %ld", what); }
extern int one(int), two(int), both(int), chain(int), part(int);
int main(int argc, char **argv)
{
	(void) argv;
#define ROW(f) do { printf(#f ":"); printf(" -> %d\n", f(argc + 6)); } while (0)
	ROW(one); ROW(two); ROW(both); ROW(chain); ROW(part);
	return 0;
}
