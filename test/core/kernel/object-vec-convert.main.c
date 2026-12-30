/* object-vec-convert.c's harness. Arbace's own, EPL-1.0. */
int printf(const char *, ...);
#define V(t, n) __attribute__((__vector_size__((n) * sizeof(t)))) t
typedef V(int, 4) ints;
typedef V(float, 4) floats;
typedef V(double, 4) doubles;
typedef V(signed char, 4) bytes;
typedef V(unsigned long, 4) longs;
void to_floats(floats *, const ints *), to_ints(ints *, const doubles *), to_longs(longs *, const bytes *), to_bytes(bytes *, const longs *);
int main(void)
{
	ints i = { 3, -4, 1 << 30, 0 }, j;
	floats f;
	doubles d = { 1.75, -2.25, 1e6, 0.4 };
	bytes b = { -1, 2, -128, 127 }, c;
	longs l;
	to_floats(&f, &i);
	to_ints(&j, &d);
	to_longs(&l, &b);
	for (int k = 0; k < 4; k++)
		printf("%.1f %d %lx\n", f[k], j[k], l[k]);
	l += 0x1fe;
	to_bytes(&c, &l);
	printf("%d %d %d %d\n", c[0], c[1], c[2], c[3]);
	return 0;
}
