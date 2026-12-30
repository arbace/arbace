/* object-by-value.c's harness. Arbace's own, EPL-1.0. */
int printf(const char *, ...);
struct mixed { unsigned char a; unsigned int b : 9; unsigned long c; };
struct inner { unsigned int low : 5, high : 7; };
struct holds { unsigned int a; struct inner in; unsigned long c; };
struct __attribute__((packed)) apart { unsigned char a; unsigned int x; };
struct __attribute__((packed)) three { unsigned short a; unsigned char b; };
struct bytes { unsigned char a[13]; };
union either { unsigned long a; unsigned char b[12]; };
struct flex { unsigned int n; char z[]; };
extern int r_mixed(struct mixed, int), r_holds(struct holds, int), r_apart(struct apart, int), r_three(struct three, int), r_bytes(struct bytes, int),
	r_either(union either, int), r_flex(struct flex, int), calls(void);
extern struct apart made(int);
int c_mixed(struct mixed s, int n) { return (s.a + s.b * 10 + (int) s.c * 100) * n; }
int c_holds(struct holds s, int n) { return (s.a + s.in.low * 10 + s.in.high * 100 + (int) s.c * 1000) * n; }
int c_apart(struct apart s, int n) { return (s.a + s.x * 10) * n; }
int c_three(struct three s, int n) { return (s.a + s.b * 10) * n; }
int c_bytes(struct bytes s, int n) { return (s.a[0] + s.a[12] * 10) * n; }
int c_either(union either s, int n) { return (s.b[0] + s.b[11] * 10) * n; }
int c_flex(struct flex s, int n) { return s.n * n; }
int main(void)
{
	struct mixed m = { 1, 2, 3 }; struct holds h = { 4, { 5, 6 }, 7 }; struct apart p = { 8, 9 }; struct three t = { 10, 11 };
	struct bytes b = { { 12, [12] = 13 } }; union either e = { .b = { 14, [11] = 15 } }; struct flex f = { 16 };
	printf("%d %d %d %d\n", r_mixed(m, 2), r_holds(h, 3), r_apart(p, 5), r_three(t, 7));
	printf("%d %d %d\n", r_bytes(b, 11), r_either(e, 13), r_flex(f, 17));
	p = made(7);
	printf("%d %d %d\n", p.a, (int) p.x, calls());
	return 0;
}
