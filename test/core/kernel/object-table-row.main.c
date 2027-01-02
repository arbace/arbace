/* Beside object-table-row.c. */
int printf(const char *, ...);
long day(unsigned char), from_hour(unsigned char, unsigned), pair(unsigned), by_step(unsigned), whole_day(unsigned char), left(unsigned);
void redraw(unsigned, unsigned short);
int main(void)
{
	for (unsigned i = 0; i < 3; i++) printf("%ld %ld %ld %ld\n", day(i), pair(i + 2), by_step(i + 2), whole_day(i));
	for (unsigned hour = 0; hour < 4; hour++) printf("%ld\n", from_hour(1, hour));
	printf("%ld\n", from_hour(0, 0));
	printf("%ld %ld %ld\n", left(0), left(3), left(4));
	redraw(3, 11);
	printf("%ld %ld\n", pair(3), by_step(2));
	return 0;
}
