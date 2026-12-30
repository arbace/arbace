/* Beside object-table-row.c. */
typedef unsigned long size;
int printf(const char *, ...);
static unsigned char slate[64];
void *board(size n) { printf("board of %lu\n", n); return slate; }
void past_the_table(size asked, size left) { printf("asked %lu, left %lu\n", asked, left); }
void chalk(void *to, const void *from, size n) { (void)from; printf("%d %lu\n", to == slate, n); }
void *day(unsigned char), *from_hour(unsigned char, unsigned), *pair(unsigned), *by_step(unsigned), *whole_day(unsigned char);
long left(unsigned);
int main(void)
{
	for (unsigned i = 0; i < 3; i++) { day(i); pair(i + 2); by_step(i + 2); whole_day(i); from_hour(i, 1); from_hour(1, i + 1); }
	printf("%ld %ld %ld\n", left(0), left(3), left(4));
	return 0;
}
