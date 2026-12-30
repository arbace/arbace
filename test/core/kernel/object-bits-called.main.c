/* object-bits-called.c's caller. Arbace's own, EPL-1.0. */
int printf(const char *, ...);
struct flags {
	unsigned read : 3, written : 5;
	int both : 9;
	unsigned watched : 4, unused : 7, given : 6, placed : 2;
	unsigned long behind : 40;
};
struct parcel { unsigned weight : 12, kind : 4; };
extern struct flags first; extern struct parcel kept;
int read_one(const struct flags *f); void write_one(struct flags *f, unsigned n); int both_ways(struct flags *f); int watch(const volatile struct flags *f);
struct flags made(int n); unsigned long twice(const struct flags *f); void copy(struct parcel *to, const struct parcel *from);
int main(void)
{
	struct parcel a = { 4000, 11 }, b = { 1, 2 };
	struct flags v;
	write_one(&first, 40);
	int w = both_ways(&first);
	printf("%d %d %d %d %d %d %d %d\n", read_one(&first), first.written, w, first.both, watch(&first), first.unused, first.given, first.placed);
	v = made(77);
	copy(&b, &a);
	printf("%d %d %lx %d %d %d\n", v.given, v.read, twice(&first), b.weight, kept.kind, first.watched);
	return 0;
}
