struct S { long a, b, c; };
struct S c_g(int k) { struct S r; r.a = r.b = 0; r.c = k; return r; }
struct S c_u(short x, unsigned char y, int z) { struct S r = { x, y, z }; return r; }
extern struct S x_g(int k), x_u(short, unsigned char, int);
int printf(const char *, ...);
void c_calls(void) { struct S r = x_g(-3); printf("%ld %ld %ld\n", r.a, r.b, r.c); r = x_u(-2, 200, -5); printf("%ld %ld %ld\n", r.a, r.b, r.c); }
