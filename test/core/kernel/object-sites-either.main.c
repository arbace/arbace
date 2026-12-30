/* Beside object-sites-either.c. Arbace's own, EPL-1.0. */
#include <stdio.h>
#include <string.h>
typedef unsigned long size;
void too_short(void) { puts("too short"); }
void paint(void *wood, size n) { memset(wood, 1, n); }
long null_or_mine(int), null_or_part(int), one_of_two(int), by_arms(int), leant(int), unsaid(int, size), shorter(int, size), benches(int), long_bench(void);
int wet, shavings;
static unsigned char wood[4][8192];
void *sawn(int tree, size n) { printf("[%d: %lu] ", tree, n); return tree > 3 ? 0 : wood[tree]; }
void *split(size n) { printf("[%lu] ", n); return wood[3]; }
struct tray { int mark; int pens[3]; }; struct desk { struct tray *tray; int legs; }; struct office { struct desk *desk; };
long pens(struct desk *), far_pens(struct office *), held_pens(struct office *);
struct wish { union { int *seats; long number; }; long rest; };
int wished(struct wish *);
struct pad { int lines; int line[7]; }; struct ring { struct pad *front, *left, *right; };
int turned(struct ring *, int);
struct clock { int hour; unsigned char *dial; }; struct smith { void (*wind)(struct clock *); };
int wound(struct smith *);
static void wind(struct clock *c) { c->hour += 2; c->dial = wood[2]; }
int main(void)
{
	for (int i = 0; i < 4 * 8192; i++) wood[i / 8192][i % 8192] = i % 251;
	for (int k = 0; k < 3; k++) printf("%ld %ld %ld %ld %ld %ld %ld\n", null_or_mine(k), null_or_part(k), one_of_two(k), by_arms(k), leant(k), unsaid(k, 2 + 5 * k), shorter(k, 3 * k + 3));
	for (wet = 0; wet < 2; wet++)
		for (shavings = 0; shavings < 4; shavings += 2) {
			for (int tree = 0; tree < 5; tree += 1 + 2 * (tree > 0)) printf("%ld ", benches(tree));
			printf("%ld, ", long_bench());
			printf("%d shavings\n", shavings);
		}
	struct tray a[4] = { { 5, { 1, 2, 3 } }, { 6, { 7, 8, 9 } }, { 10, { 11, 12, 13 } } }; struct desk d = { a, 4 }; struct office o = { &d };
	printf("%ld ", pens(&d)); printf("%ld ", far_pens(&o)); printf("%ld\n", held_pens(&o));
	int seats[6] = { 21, 22, 23, 24, 25, 26 }; struct wish w = { { seats }, 1 };
	printf("%d ", wished(&w));
	printf("%ld %d\n", w.rest, w.seats == seats);
	for (int times = 0; times < 5; times++) {
		struct pad x = { 100, { 0 } }, y = { 200, { 0 } }, z = { 300, { 0 } }; struct ring r = { &x, &y, &z };
		printf("%d ", turned(&r, times)); printf("%d %d %d\n", x.lines, y.lines, z.lines);
	}
	struct smith s = { wind };
	printf("%d\n", wound(&s));
	return 0;
}
