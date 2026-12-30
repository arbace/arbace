/* The harness of object-sites-acts-never.c: a division by 0 that nobody comes to, and nothing is counted. Arbace's own, EPL-1.0. */
struct bin { long year; unsigned sacks; };
extern int printf(const char *, ...);
int tally;
int weigh(const struct bin *b) { return b->sacks / 9; }
int by_const(const struct bin *), no_call(const struct bin *), divided(unsigned, unsigned), by_call(const struct bin *), by_store(unsigned), weighed(const struct bin *, unsigned), first_off(const struct bin *);
int main(void)
{
	struct bin b = { 1868, 90 };
	printf("%d %d %d %d\n", by_const(&b), no_call(&b), divided(5, 0), by_call(&b));
	printf("%d %d %d %d\n", by_store(60), tally, weighed(0, 8), first_off(0));
	return 0;
}
