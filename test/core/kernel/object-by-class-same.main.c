/* object-by-class-same.c's harness: both ways. Arbace's own, EPL-1.0. */
int printf(const char *, ...);
typedef int four __attribute__((__vector_size__(16)));
typedef int eight __attribute__((__vector_size__(32)));
struct small { unsigned a : 3, b : 29; float f; };
struct floats { float x, y; int z; };
struct aligned { long a; } __attribute__((__aligned__(16)));
struct empty { };
struct pair { long double x, y; };
struct lanes { four a, b; };
_Complex double pair(_Complex double);
_Complex float turned(int, _Complex float);
int small(struct small, int), floats(int, struct floats, float), aligned(int, struct aligned, int), empties(int, struct empty, int), lanes(struct lanes, int), both(int, struct pair),
	wide(int, eight), calls(void);
eight made(int);
int c_small(struct small s, int x) { return s.a + s.b * x + (int)s.f; }
int c_floats(int x, struct floats f, float g) { return (int)(f.x + f.y * g) * f.z + x; }
int c_lanes(struct lanes l, int x) { return l.a[1] * x + l.b[2]; }
int c_pair(int x, struct pair p) { return (int)p.x * x + (int)p.y; }
int c_eight(int x, eight v) { return v[7] * x + v[0]; }
int main(void)
{
	struct small s = { 1, 5, 2.5f }; struct floats f = { 1.5f, 2.5f, 3 }; struct aligned a = { 4 }; struct empty e;
	struct lanes l = { { 1, 2 }, { 3, 4, 5 } }; struct pair p = { 6, 7 }; eight v = { 8, 0, 0, 0, 0, 0, 0, 9 };
	_Complex double z = 2; _Complex float y = 3; z = pair(z); y = turned(4, y); v = v + made(20);
	printf("%d %d %d\n", (int)__real__ z, (int)__real__ y, (int)__imag__ y);
	printf("%d %d %d %d\n", small(s, 3), floats(5, f, 6), aligned(1, a, 2), empties(9, e, 4));
	printf("%d %d %d %d\n", lanes(l, 3), both(4, p), wide(5, v), calls());
	return 0;
}
