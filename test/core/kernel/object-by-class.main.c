/* object-by-class.c's harness, for its mutant. Arbace's own, EPL-1.0. */
int printf(const char *, ...);
typedef int four __attribute__((__vector_size__(16)));
typedef int two __attribute__((__vector_size__(8)));
typedef double doubles_t __attribute__((__vector_size__(16)));
struct held { four v; };
struct crate_of { long double x; };
four theirs(four v) { return v + v; }
int its_caller(int), whole(long double), lane(four), short_lane(two), doubles(doubles_t, double), in_one(struct held), boxed(struct crate_of), calls(int), through(four (*)(four), int);
long double gives(int);
_Complex long double turned(int);
void *address(void);
int main(void)
{
	four v = { 1, 22, 3, 4 };
	two w = { 5, 66 };
	struct held h = { v };
	doubles_t d = { 2, 3 };
	struct crate_of b = { 7 };
	printf("%d %d %d %d\n", its_caller(3), whole(9), (int)gives(5), (int)__real__ turned(6));
	printf("%d %d %d %d\n", lane(v), short_lane(w), in_one(h), boxed(b));
	printf("%d %d %d %d\n", doubles(d, 5), calls(8), through(theirs, 9), ((int (*)(four))address())(v));
	return 0;
}
