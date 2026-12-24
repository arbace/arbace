// cpp-abi-2-1224: union { long double a; int b; }: INTEGER merged into the first eightbyte, X87UP in the second not
// preceded by X87, so MEMORY (§3.2.3's post merger (b)) as an argument and as a result; beside it unions and a struct in
// registers. Prints f 3 4 5 6, main 5 0 0 0
extern "C" int printf(const char *, ...);
#define F(...) printf("%s %ld %ld %ld %ld\n", __func__, (long)__VA_ARGS__)
union S { int a; float b; }; union T { double a; long b; }; union U { long double a; int b; }; struct V { float a; int b; float c; };
U f(S s, T t, U u, V v) { F(s.a, (long)t.b, (long)u.b, (long)v.c); return u; }
int main() { S s; s.a = 3; T t; t.b = 4; U u; u.a = 0; u.b = 5; V v; v.a = 1; v.b = 2; v.c = 6; u = f(s, t, u, v); F(u.b, 0L, 0L, 0L); }
