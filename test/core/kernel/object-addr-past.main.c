/* object-addr-past.c's second unit and hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
struct part { unsigned short lo, hi; };
struct shelf { int height; struct part p; unsigned char rows[3]; union { long whole; struct part q; }; };
struct room { int doors; struct shelf s[4]; struct shelf *more; int after; };
extern struct shelf shelves[4];
long first(int), inner(int), decayed(int), element(int), twice(int, int), row(int), cell(int), within(int), behind(struct room *, int), whole(struct room *, int),
	far(struct room *, int), in_hall(int), in_union(int), mark(int), own(int), stepped(int *);
int walk(int), get(int);
void put(int, int);
int hold(void *p) { return p != 0; }
int main(void)
{
	static struct room r;
	r.more = shelves;
	for (int i = 0; i < 4; i++) { shelves[i].p.lo = i + 1; put(i, 7 * i); }
	for (int n = -1; n <= 4; n++) {
		int m = n;
		printf("%d: %ld %ld %ld %ld %ld %ld", n, first(n), inner(n), decayed(n), element(n), twice(n, 3), twice(n, -n));
		printf(" %ld %ld %ld %ld %ld %ld", row(n), cell(n), within(n), behind(&r, n), whole(&r, n), far(&r, n));
		printf(" %ld %ld %ld %ld %ld\n", in_hall(n), in_union(n), mark(n), own(n), stepped(&m));
	}
	printf("%d %d %d\n", walk(4), get(0), get(3));
	return 0;
}
