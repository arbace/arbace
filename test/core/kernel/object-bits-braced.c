/* A bit-field's value in braces of its own behind a designator, `.b = { 3 }`: its one value, as of any other scalar (C17 6.7.9p11), in a function's
   object and in a static's (doc/core/SPEC.md §15.63). Arbace's own, EPL-1.0. */
/* c2r-mutant: bits-braced */
struct bits { unsigned a : 3, b : 5; int c; };
struct bits first = { .b = { 3 }, .a = 1 };
int second(int x)
{
	struct bits v = { .b = { x }, .c = { 4 } };
	return v.a + 10 * v.b + 1000 * v.c;
}
int in_order(int x)
{
	struct bits v = { { 2 }, { x }, { 5 } };
	return v.a + 10 * v.b + 1000 * v.c;
}
