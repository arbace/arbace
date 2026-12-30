/* object-refused-rust.c's harness. Arbace's own, EPL-1.0. */
int printf(const char *, ...);
struct link { struct link *next; long weight; };
struct item { int id; struct { char tag; struct link at; } in; };
long owner(struct link *), parts(long);
unsigned long far(void);
int guarded(int), wrong_read(int), past(int), one_of_two(int);
int main(void)
{
	struct item i = { 40, { 1, { 0, 2 } } };
	printf("%ld %lu %d %d\n", owner(&i.in.at), far(), guarded(0), wrong_read(0));
	printf("%d %d %d %d %ld\n", past(0), past(3), one_of_two(0), one_of_two(8), parts(3));
	return 0;
}
