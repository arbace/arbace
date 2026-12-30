/* kernel-survey-2-1226 (doc/core/SPEC.md §15.60, 5): structures and a union by value, which gcc and rustc pass alike: bit-fields among other
   members, packed ones (on the stack for both), three packed bytes, an array, a flexible member. Each goes both ways. Arbace's own, EPL-1.0. */
struct mixed { unsigned char a; unsigned int b : 9; unsigned long c; };
struct inner { unsigned int low : 5, high : 7; };
struct holds { unsigned int a; struct inner in; unsigned long c; };
struct __attribute__((packed)) apart { unsigned char a; unsigned int x; };
struct __attribute__((packed)) three { unsigned short a; unsigned char b; };
struct bytes { unsigned char a[13]; };
union either { unsigned long a; unsigned char b[12]; };
struct flex { unsigned int n; char z[]; };
extern int c_mixed(struct mixed, int), c_holds(struct holds, int), c_apart(struct apart, int), c_three(struct three, int), c_bytes(struct bytes, int),
	c_either(union either, int), c_flex(struct flex, int);
int r_mixed(struct mixed s, int n) { return (s.a + s.b + (int) s.c) * n; }
int r_holds(struct holds s, int n) { return (s.a + s.in.low + s.in.high + (int) s.c) * n; }
int r_apart(struct apart s, int n) { return (s.a + s.x) * n; }
int r_three(struct three s, int n) { return (s.a + s.b) * n; }
int r_bytes(struct bytes s, int n) { return (s.a[0] + s.a[12]) * n; }
int r_either(union either s, int n) { return (s.b[0] + s.b[11]) * n; }
int r_flex(struct flex s, int n) { return s.n * n; }
struct apart made(int n) { struct apart s = { n, n * 1000 }; return s; }
int calls(void)
{
	struct mixed m = { 1, 2, 3 }; struct holds h = { 4, { 5, 6 }, 7 }; struct apart p = { 8, 9 }; struct three t = { 10, 11 };
	struct bytes b = { { 12, [12] = 13 } }; union either e = { .b = { 14, [11] = 15 } }; struct flex f = { 16 };
	return c_mixed(m, 2) + c_holds(h, 3) * 2 + c_apart(p, 5) * 3 + c_three(t, 7) * 5 + c_bytes(b, 11) * 7 + c_either(e, 13) * 11 + c_flex(f, 17) * 13;
}
