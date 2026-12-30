/* Beside object-sites-stored-less.c. Arbace's own, EPL-1.0. */
typedef unsigned long size;
int printf(const char *, ...);
struct lamp { int nights; char *oil, *wick; };
static char shelf[2][1200];
static int jugs;
char *jug(size n) { printf("a jug of %lu\n", n); return shelf[jugs++ % 2]; }
void dry(void) { printf("dry\n"); }
int fuel(struct lamp *, int);
int main(void)
{
	struct lamp l = { 6, 0, 0 };
	for (int hours = 0; hours < 1200; hours += 1199) {
		int left = fuel(&l, hours);
		printf("%d %d %d %c\n", left, l.oil == shelf[0], l.wick == shelf[1], l.oil[hours]);
	}
	return 0;
}
