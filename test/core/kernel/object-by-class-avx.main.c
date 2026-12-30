/* object-by-class-avx.c's harness, for its mutant. Arbace's own, EPL-1.0. */
int printf(const char *, ...);
#define AVX __attribute__((__target__("avx")))
typedef int eight __attribute__((__vector_size__(32)));
struct one { eight v; };
AVX int wide(int, eight), held(struct one, int);
AVX eight made(int);
AVX int main(void)
{
	eight v = { 8, 6, 0, 0, 0, 0, 0, 9 }; struct one s = { v };
	int a = wide(5, v), b = held(s, 7);
	v = made(20);
	printf("%d %d %d %d\n", a, b, v[0], v[7]);
	return 0;
}
