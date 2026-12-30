/* object-atomic-aligned.c's harness. Arbace's own, EPL-1.0. */
int printf(const char *, ...);
typedef struct { int from, to; } Span;
typedef struct { short x, y; } Dot;
unsigned rests(int), given(_Atomic Span, char, _Atomic Dot);
long moved(long);
int main(void)
{
	Span s = { 1, 2 };
	Dot d = { 3, 4 };
	for (int i = 0; i < 8; i++) printf("%u ", rests(i));
	printf("\n%ld %ld %ld\n%u\n", moved(5), moved(1L << 32), moved(0), given(s, 0, d));
	return 0;
}
