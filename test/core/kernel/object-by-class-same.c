/* Values of other kinds than integers that gcc and rustc pass alike: a complex double, floats beside integers, a structure aligned to 16 whose second word
   is empty, one of no member, and of over 16 bytes two long doubles, two vectors, and without AVX a vector of 32 (doc/core/SPEC.md §15.67). Arbace's own, EPL-1.0. */
typedef int four __attribute__((__vector_size__(16)));
typedef int eight __attribute__((__vector_size__(32)));
struct small { unsigned a : 3, b : 29; float f; };
struct floats { float x, y; int z; };
struct aligned { long a; } __attribute__((__aligned__(16)));
struct empty { };
struct pair { long double x, y; };
struct lanes { four a, b; };
extern int c_small(struct small, int), c_floats(int, struct floats, float), c_lanes(struct lanes, int), c_pair(int, struct pair), c_eight(int, eight);
_Complex double pair(_Complex double z) { __real__ z += 1; return z; }
_Complex float turned(int x, _Complex float z) { __imag__ z += x; return z; }
int small(struct small s, int x) { return s.b * x + (int)s.f; }
int floats(int x, struct floats f, float g) { return (int)(f.x + f.y + g) * f.z + x; }
int aligned(int x, struct aligned a, int y) { return x + 10 * a.a + 100 * y; }
int empties(int x, struct empty e, int y) { return x - y; }
int lanes(struct lanes s, int x) { return s.a[1] * x + s.b[2]; }
int both(int x, struct pair p) { return (int)p.x * x + (int)p.y; }
int wide(int x, eight v) { return v[7] * x + v[0]; }
eight made(int x) { eight v = { x, 0, 0, 0, 0, 0, 0, 3 }; return v; }
int calls(void)
{
	struct small s = { 1, 5, 2.5f }; struct floats f = { 1.5f, 2.5f, 3 }; struct lanes l = { { 1, 2 }, { 3, 4, 5 } }; struct pair p = { 6, 7 }; eight v = { 8, 0, 0, 0, 0, 0, 0, 9 };
	return c_small(s, 2) + 3 * c_floats(1, f, 4) + 5 * c_lanes(l, 6) + 7 * c_pair(8, p) + 11 * c_eight(10, v);
}
