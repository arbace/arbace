/* Beside object-bytes-counted.c. */
#include <stdio.h>
typedef unsigned long size;
struct shelf { int held; short tag; int books[]; };
struct drawer { long id; unsigned char held; char pens[]; };
struct chest { char lid[8]; struct { int held; int kind; long coats[]; }; };
static long room[4][32];
void *fetch(size n) { return room[3]; }
void note(void *p, size n) { }
long books(struct shelf *), book(struct shelf *, int), still(struct shelf *), pens(struct drawer *), coats(struct chest *), made(size, int), kept(struct shelf *), given(struct shelf *), fill(struct shelf *, int), known(int), own(int), whole(struct shelf *), beyond(struct shelf *, int), apiece(struct chest *, int);
int main(void)
{
	struct shelf *s = (void *)room[0]; struct drawer *d = (void *)room[1]; struct chest *c = (void *)room[2];
	s->held = 5; d->held = 200; c->held = 3;
	printf("%ld %ld %ld %ld %ld %ld\n", books(s), book(s, 2), book(s, 7), still(s), pens(d), coats(c));
	printf("%ld %ld %ld\n", made(100, 5), made(20, 5), given(s));
	printf("%ld %ld\n", fill(s, 20), fill(s, 21));
	printf("%ld\n", kept(s));
	s->held = -4; printf("%ld %ld\n", books(s), fill(s, 1));
	printf("%ld %ld %ld %ld\n", known(3), known(9), own(1), own(5));
	s->held = 6; printf("%ld %ld %ld %ld\n", whole(s), beyond(s, 4), beyond(s, -1), apiece(c, 1));
	return 0;
}
