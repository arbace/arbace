/* object-refused-tail.c's harness (core-kernel c2r-objects-judge): gcc takes the fixture, c2r refuses it. Arbace's own, EPL-1.0. */
#include <stdio.h>
struct two { long a; int n; char data[]; };
struct three { long a, b; int n; char data[]; };
void see(void *p) { printf("%d\n", *(int *)p); }
struct two made(int n) { return (struct two){ .a = n, .n = n + 1 }; }
struct two two_back(struct two *);
struct three three_back(struct three *);
void called(struct two *, int), declared(struct two *, struct two *, int), member(struct two *);
int main(void)
{
	struct two t = { 1, 2 }, d; struct three h = { 3, 4, 5 };
	called(&d, 6); declared(&t, &d, 0); member(&t);
	printf("%d %d %ld\n", two_back(&t).n, three_back(&h).n, d.a);
	return 0;
}
