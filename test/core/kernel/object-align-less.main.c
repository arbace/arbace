/* Beside object-align-less.c. */
int printf(const char *, ...);
int put(int, char); long sum(int), numbers(void); int mark(int); unsigned long pin(int);
struct block { char a[64]; } __attribute__((aligned(64)));
unsigned long low_bits(void), at(long), yard_bits(void); extern char odd[], yard[]; extern struct tag { int n, of; } tag;
char stow(long, char), press(long, char);
extern struct block same, bare, more, strict, first, later;
int main(void)
{
	printf("%d %ld %ld\n", put(1, 'a'), sum(1), numbers());
	printf("%d\n", (int)(((unsigned long)&same | (unsigned long)&bare | (unsigned long)&strict | (unsigned long)&first | (unsigned long)&later) % 64 + (unsigned long)&more % 256));
	printf("%d %d\n", low_bits() == ((unsigned long)odd & 63), at(21) == (unsigned long)odd + 21);
	printf("%d %d %d\n", stow(16383, 3), press(4095, 4), yard_bits() == ((unsigned long)yard & 16383) && !(yard_bits() & 4095));
	printf("%d\n", mark(77));
	int same_bits = pin(5) == ((unsigned long)&tag & 31);
	printf("%d %d %d\n", same_bits, tag.n, tag.of);
	return 0;
}
