/* object-bits-braced.c's harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
extern int printf(const char *, ...);
struct bits { unsigned a : 3, b : 5; int c; };
extern struct bits first;
int second(int x), in_order(int x);
int main(void)
{
	printf("%d %d %d %d %d\n", first.a, first.b, first.c, second(7), in_order(9));
	return 0;
}
