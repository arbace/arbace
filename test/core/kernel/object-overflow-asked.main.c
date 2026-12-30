/* object-overflow-asked.c's harness. Arbace's own, EPL-1.0. */
int printf(const char *, ...);
int asks;
int fits_byte(long, int), fits_word(unsigned long, unsigned long), fits_parts(long, long), fits_wide(long, unsigned long), asked(int), named(long, long);
static const long ends[] = { 0, 1, -1, 15, 16, 17, 31, 32, -32, -33, 63, 64, -64, -65, 127, 128, -128, -129, 0x7fffffff, 0x80000000, -0x80000000L, -0x80000001L,
	0xffffffff, 0x100000000, 0x7fffffffff, 0x8000000000, -0x8000000000, 0x7fffffffffffffff, -0x7fffffffffffffff - 1 };
int main(void)
{
	const int n = sizeof ends / sizeof *ends;
	for (int i = 0; i < n; i++) {
		unsigned long all = 0;
		for (int j = 0; j < n; j++) {
			long a = ends[i], b = ends[j];
			printf("%d%d%d%d%d ", fits_byte(a, b), fits_word(a, b), fits_parts(a, b), fits_wide(a, b), asked(a));
			all = all * 31 + named(a, b);
		}
		printf("%lx\n", all);
	}
	printf("%d\n", asks);
	return 0;
}
