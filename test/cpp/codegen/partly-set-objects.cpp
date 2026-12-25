// cpp-loud-1224: a static object whose constructor leaves a member without a value is no constant, filled at the program's start in its place; one
// that has every value, and one whose constructor sets nothing, are constant before ([basic.start.static], [expr.const]/2)
extern "C" int printf(const char *, ...);
template <int N> struct il { static constexpr int v = N; };
constexpr int o(char) { return 1; } constexpr int o(int) { return 2; } constexpr int o(bool) { return 3; }
struct P { int a; int b = 2; }; struct Q { P p; int c = 3; }; struct Em {}; struct R { Em e; int x = 4; Em f[2]; }; struct S2 { int x; int y; }; struct T { S2 s; int z = 1; }; struct U2 { int z = 1; S2 s = S2(); int *p = nullptr; };
struct V { int x = 1; }; struct W { int x = 1; union { int a = 7; char b; }; }; struct X { int k; int *q; }; struct Y : X { int m = 1; }; struct Z1 : Em { int m = 1; }; struct A3 { int a[3]; int n = 5; };
extern P p; extern Q q; extern R r; extern S2 s; extern T t; extern U2 u; extern V v; extern W w; extern Y y; extern Z1 z; extern A3 a; extern unsigned long ul; struct NB { int x = 1; bool b = !0; unsigned m = ~1u; long l = -~3; }; extern NB nb;
int e1 = p.b, e2 = q.c, e3 = r.x, e4 = s.x, e5 = t.z, e6 = u.z, e7 = v.x, e8 = w.x + w.a, e9 = y.m, e10 = z.m, e11 = a.n, e12 = nb.x + nb.b + nb.m + nb.l;
struct Zl { int y = 4; int a[0]; Em b[2]; }; extern Zl zl; int e13 = zl.y; Zl zl;
P p; Q q; R r; S2 s; T t; U2 u; V v; W w; Y y; Z1 z; A3 a; NB nb;
int main() {
  printf("%d %d %d %d %d %d %d %d %d %d %d %d %d\n", e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11, e12, e13);
  printf("%d %d %d %d %d %d %d\n", il<o('ab')>::v, il<o('a')>::v, il<o('\'')>::v, il<o('\n')>::v, il<o('\x41')>::v, il<o('\101')>::v, il<o('\0')>::v);
}
