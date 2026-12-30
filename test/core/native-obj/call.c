/* Our own writing (knative-1226): calls by System V both ways. The other side (call.main.c) leaves what the convention leaves undefined.
 * nobj-mutant: raw-params
 * nobj-mutant: one-place
 * nobj-mutant: branch:pick_one:1
 */
typedef _Bool bool;
typedef int (*two_t)(const void *, const void *);
extern int say(const char *, ...);
extern bool ready(unsigned char c, short s);
extern signed char low(int);
extern unsigned short wide(int);
int narrow(signed char a, unsigned char b, short c, unsigned short d, int e, unsigned int f, bool g, signed char h, unsigned int i, long j)
{
	say("%d %d %d %d %d %u %d %d %u %ld\n", a, b, c, d, e, f, g, h, i, j);
	return a + b + c + d + e + (int)f + g + h + (int)i + (int)j;
}
long wide_cmp(int a, unsigned int b) { return (long)a - (long)b; }
int taken(int x) { return ready((unsigned char)x, (short)-x) ? low(x) : wide(x); }
static int twice(two_t f, const void *a, const void *b) { return f(a, b) * 2 + f(b, a); }
static int by_int(const void *a, const void *b) { return *(const int *)a - *(const int *)b; }
int through(two_t f, int a, int b) { return twice(f ? f : by_int, &a, &b); }
long fact(int n) { return n < 2 ? 1 : n * fact(n - 1); }
int pick_one(int k)
{
	switch (k) {
	case 1: return 10;
	case 2: case 3: return 20;
	case 10 ... 20: k += 5; /* on into the next */
	case 30: return k;
	case -4: return -40;
	default: break;
	}
	return 0;
}
int nested(int a, int b, int c)
{
	int i, j, n = 0, m = a * 3, l = b ^ c;
	for (i = 0; i < a; i++) {
		int t = i * b;
		for (j = i; j < c; j++) {
			if ((t + j) % 3 == 0) continue;
			if (n > 100000) goto out;
			n += t * j + m - l;
			m ^= n >> 3;
		}
		l += t;
	}
out:
	return n + m * l;
}
