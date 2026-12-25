extern "C" int printf(const char *, ...);
// cpp-small-loud-1225: a switch whose condition is a declaration ([stmt.pre]/4): the variable is named in the body, lives to the switch's end, hides an outer one
struct E { int v; constexpr operator int() const { return v; } }; struct D { int v; ~D() { printf("~%d ", v); } operator int() const { return v % 3; } }; enum class K { a, b };
int f(int c) { switch (int e = c) { case 1: return 10 + e; case 2: e += 5; default: return e; } } int g(int c) { switch (E e{c}) { case 2: return e.v + 20; } return 0; }
int h(int e) { switch (int i = 1; int k = e + i) { case 4: { int e = k; return e * i; } } return e; } int d(int n) { switch (D x{n}) { case 0: printf("zero "); break; case 1: printf("one "); return x.v; default: printf("two "); } printf("end "); return -1; }
constexpr int c(int n) { int r = 0; for (int i = 0; i < n; i++) switch (const int e = i) { case 0: r += 1; break; case 1: continue; default: r += e * 10; } return r; } template <class T> int t(T x) { switch (T y = x) { case T(1): return 1 + (int)y; default: return 9; } }
int k(K x) { switch (auto y = x) { case K::a: return 1; case K::b: return y == x ? 2 : 3; } return 0; } int s(int c) { int r = 0; switch (int &e = c) { case 3: e = 7; } return c + r; } static_assert(c(4) == 51);
int main() { printf("%d %d %d %d %d %d %d\n", f(1), f(2), f(5), g(2), g(3), h(3), h(5)); int a = d(3), b = d(4), e = d(5); printf("%d %d %d\n", a, b, e); printf("%d %d %d %d %d %d\n", c(4), t(1), t(2L), k(K::a), k(K::b), s(3)); }
