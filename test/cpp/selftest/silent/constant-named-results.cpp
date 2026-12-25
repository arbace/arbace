// cpp-owed-4-1225: constexpr objects that hold their own address, returned by name
extern "C" int printf(const char *, ...); struct R { const R *me; int k; constexpr R(int n) : me(this), k(n) { } }; constexpr R nr() { R x(4); x.k = 5; return x; } constexpr R nr1(bool b) { R x(4), y(5); if (b) return x; return y; } struct W { R r; int z; }; constexpr W w() { W v{R(1), 2}; return v; }
struct D { const D *me; int k; constexpr D(int n) : me(this), k(n) { } constexpr ~D() { } }; constexpr D nd() { D x(4); return x; }
extern const R r, r1; extern const W v; extern const D d; int a = r.k, b = r.me == &r, b1 = r1.me == &r1, c = v.r.me == &v.r, e = d.me == &d, f = d.k; const R r = nr(), r1 = nr1(true); const W v = w(); const D d = nd();
int main() { printf("%d %d %d %d %d %d | %d %d %d %d\n", a, b, b1, c, e, f, r.me == &r, r1.me == &r1, v.r.me == &v.r, d.me == &d); }
