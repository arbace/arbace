/* object-arrow-array.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
#include <string.h>
struct tally { unsigned n; long *at; long own[3]; };
struct layer { int k; struct tally one[1], two[2]; const struct tally *fixed; volatile struct tally live[1]; };
struct game { char c; struct layer now[1]; struct layer *before; union { struct { struct tally deep[1]; }; long pad; }; };
void start(struct game *, struct layer *), play(struct game *, long *);
long score(const struct game *), next(struct game **);
unsigned *place(struct game *, int);
static int rolls;
long roll(int n) { return ++rolls + n; }
static long turned(int n, long *m) { return *m += n; }
long (*turn)(int, long *) = turned;
int main(void)
{
	static struct game g[2];
	static struct layer l;
	struct game *p = g;
	long m = 8;
	start(g, &l);
	*place(g, 0) = 70; *place(g, 1) = 90; g[0].now[0].two[1].own[0] = 1000; g[0].now[0].two[0].own[1] = 255;
	printf("%ld ", score(g));
	for (int i = 0; i < 3; i++) { play(g, &m); printf("%ld %ld ", score(g), m); }
	printf("\n%ld %ld %ld %ld\n", l.two[0].own[1], g[0].now[0].two[0].own[0], g[0].now[0].two[0].own[1], g[0].now[0].two[0].own[2]);
	g[1].now[0].one[0].n = 6;
	printf("%ld ", next(&p)); printf("%ld %d\n", next(&p), (int)(p - g));
	printf("%d\n", place(g, 0) == &g[0].now[0].two[0].n && place(g, 1) == &g[0].now[0].two[1].n);
	return 0;
}
