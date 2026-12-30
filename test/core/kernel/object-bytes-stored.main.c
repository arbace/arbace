/* Beside object-bytes-stored.c. */
typedef unsigned long size;
int printf(const char *, ...);
void *calloc(size, size), *realloc(void *, size);
struct jar { int id; unsigned count; char *notes; size len; };
struct head;
union box { struct { int kind; char *notes; } text; struct { int kind; size word; int more; } number; };
void *fetch(size n) { return calloc(n + 64, 1); }
void *grow(void *old, size n, size each) { return realloc(old, n * each + 64); }
void look(void) { }
long given(struct jar *, size), in_turn(struct jar *, size, int), beside(struct jar *, size), further(struct head **, size), header(size), named_twice(char **, size), of_union(union box *, size), overlaid(union box *, size),
	after_call(struct jar *, size), other_jar(struct jar *, struct jar *, size), through_other(struct jar *, char **, size), two_ways(struct jar *, size, int), at_count(struct jar *, size), grown(struct jar *, size),
	null_first(struct jar *, size, int);
int main(void)
{
	struct jar j = { 1, 3, 0, 0 }, k = { 2, 5, 0, 0 };
	struct head *h; union box b; char *p;
	for (size n = 7; n < 60; n += 26) {
		printf("%ld %ld %ld %ld ", given(&j, n), in_turn(&j, n, 0), in_turn(&j, n, 1), beside(&j, n));
		printf("%ld %ld %ld %ld ", further(&h, n), header(n), named_twice(&p, n), of_union(&b, n));
		printf("%ld %ld %ld %ld ", overlaid(&b, n), after_call(&j, n), other_jar(&j, &k, n), through_other(&j, &p, n));
		j.count = 3; j.id = 1;
		printf("%ld %ld %ld %ld ", two_ways(&k, n, 0), two_ways(&k, n, 1), at_count(&j, n), grown(&j, n));
		printf("%ld %ld %ld\n", null_first(&j, n, 1), null_first(&j, n, 2), null_first(&j, n, 3));
	}
	return 0;
}
