/* object-std-pads.c's harness: every function asked on a stack whose old bytes are ones. Arbace's own, EPL-1.0. */
int printf(const char *, ...);
int left_out(void), one_left(void), empty(void), empty_inside(void), nested(void), literal(void), array(int), written_over(void), array_over(int), in_union(void), again(int);
__attribute__((noipa)) int holes(const void *object, unsigned long from, unsigned long to)
{
	const unsigned char *b = object;
	int n = 0;
	for (; from < to; from++) n += b[from] != 0;
	return n;
}
__attribute__((noipa)) static void fill(void)
{
	unsigned char old[2048];
	for (int i = 0; i < 2048; i++) old[i] = 255;
	__asm__ volatile ("" : : "r" (old) : "memory");
}
static int array_3(void) { return array(3); }
static int over_3(void) { return array_over(3); }
static int again_4(void) { return again(4); }
int main(void)
{
	int (*const ask[])(void) = { left_out, one_left, empty, empty_inside, nested, literal, array_3, written_over, over_3, in_union, again_4 };
	for (unsigned i = 0; i < sizeof ask / sizeof *ask; i++) { fill(); printf("%d ", ask[i]()); }
	printf("\n");
	return 0;
}
