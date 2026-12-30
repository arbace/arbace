/* Beside object-bytes-rowed.c. */
typedef unsigned long size;
int printf(const char *, ...);
void *calloc(size, size);
struct stop { int minute, seats; };
struct line { char name[12]; int stops; struct stop at[10]; char sign[5][7]; struct { int zone; struct stop near[4]; } branch[3]; long fare; };
struct strip { unsigned mark; long cell[6]; };
struct line city;
static int steps;
int step(void) { return steps++ % 3; }
void *borrow(size n) { return calloc(n + 512, 1); }
long after_full(void), stepped(int), further(int, int), walked(int), letter(int), beside(int, int), rented(int, int), from_second(int), strip(struct strip *), strips(struct strip *, int), spliced(struct strip *, struct strip *);
int main(void)
{
	city.stops = 10;
	for (int i = 0; i < 10; i++) city.at[i].seats = i < 9;
	printf("%ld\n", after_full());
	for (int i = 0; i < 5; i++) {
		city.at[i].seats = 0;
		printf("%ld %ld %ld %ld ", after_full(), stepped(i * 2), further(i, i), walked(i + 5));
		printf("%ld %ld %ld\n", letter(i), beside(i % 3, i), rented(i, i * 24));
		{ struct strip s = { i, { 1, 2, 3 } }, t; s.cell[i] = 0; printf("%ld %ld %ld\n", strip(&s), strips(&s, i), spliced(&s, &t)); }
		from_second(i); /* (gcc has 224 less 8 a stop, c2r tells that it is lost) */
		city.at[i].seats = 1;
	}
	return 0;
}
