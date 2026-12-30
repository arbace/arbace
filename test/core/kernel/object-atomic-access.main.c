/* object-atomic-access.c's harness. Arbace's own, EPL-1.0. */
int printf(const char *, ...);
typedef struct { int from, to; } Span;
struct shelf { char row; _Atomic unsigned full; };
extern struct shelf shelves[4];
int reads(void), assigned(int), steps(void), folded(int), looped(int), flags(void), whole(Span), parts(void), order(void), local(int);
double floats(double);
long pointers(int);
unsigned members(struct shelf *, int);
/* libatomic's, asked by gcc after an update of a floating object: gcc 16 links that library by itself, 15.2 does not; no flag is read here */
void __atomic_feraiseexcept(int raised) { (void)raised; }
static long asked;
int ask(int k) { asked = asked * 7 + k; return k; }
int main(void)
{
	printf("%d %d\n", reads(), assigned(300));
	printf("%d %d %d\n", reads(), steps(), steps());
	printf("%d %d %d %d\n", folded(9), folded(-2), looped(5), looped(-4));
	printf("%d %d\n", flags(), flags());
	printf("%g %g %d\n", floats(2.25), floats(-7.5), reads());
	printf("%ld\n", pointers(3));
	Span a = { 5, 6 }, b = { 7, 8 };
	printf("%d %d %d\n", whole(a), whole(b), parts());
	printf("%u %u\n", members(&shelves[1], 2), members(&shelves[2], 2));
	printf("%d %d %ld\n", order(), local(4), asked);
	return 0;
}
