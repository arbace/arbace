/* Our own writing: call.c's other side. Its declarations are wider than the definitions, so that the bits past each type's hold noise. */
#include <stdio.h>
#include <stdarg.h>
int say(const char *f, ...) { va_list a; va_start(a, f); int r = vprintf(f, a); va_end(a); return r; }
long ready(long c, long s) { return (((unsigned char)c + (short)s) & 2) ? 0x5500 : 0x5501; }
long low(int x) { return 0x7700 | (x & 0xff); }
long wide(int x) { return 0x770000 | (x & 0xffff); }
long narrow(long, long, long, long, long, long, long, long, long, long);
long wide_cmp(long, long);
int taken(int), through(int (*)(const void *, const void *), int, int), pick_one(int), nested(int, int, int);
long fact(int);
static int max2(const void *a, const void *b) { int x = *(const int *)a, y = *(const int *)b; return x > y ? x : 2 * y; }
int main(void)
{
	long k = 0x5a5a5a5a00000000L;
	printf("%d\n", (int)narrow(k | 0x1180, k | 0x22ff, k | 0x338000, k | 0x44ffff, k | 0x80000000L, k | 0xffffffffL, k | 0x7700, k | 0x55fe, k | 0x80000001L, k));
	printf("%d\n", (int)narrow(k | 0x7f, k | 1, k | 2, k | 3, k | 4, k | 5, k | 1, k | 7, k | 8, 9));
	printf("%ld %ld\n", wide_cmp(k | 0xffffffffL, k | 0xffffffffL), wide_cmp(k | 5, 7));
	for (int i = -300; i < 300; i += 77) printf("%d ", taken(i));
	printf("\n%d %d\n", through(max2, 3, 9), through(0, 3, 9));
	printf("%ld\n", fact(20));
	for (int i = -5; i < 32; i++) printf("%d ", pick_one(i));
	printf("\n%d %d %d\n", nested(7, 11, 40), nested(0, 1, 2), nested(50, -3, 60));
	return 0;
}
