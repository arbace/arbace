// cx2-assert-1225: in a constant expression, the temporaries a reference extends through ?:, a comma, a member and an array's element ([class.temporary]/6), each destroyed once at the block's end; the arm that is no temporary, by its own declaration alone; clang++ 23's output, g++ 15.2 crashes on the ?: and agrees on the rest
extern "C" int printf(const char *, ...);
struct C { int v; int *n; constexpr C(int v, int *n) : v(v), n(n) {} constexpr ~C() { ++*n; v = -1; } };
struct A { C a[2]; }; struct M { C m; };
constexpr int arm(bool b) { int n = 0, r = 0; { C c(13, &n); const C &k = b ? static_cast<const C &>(C(2, &n)) : c; r = k.v * 10 + n; } return r * 10 + n; }
constexpr int arms(bool b) { int n = 0, r = 0; { const C &k = b ? static_cast<const C &>(C(2, &n)) : static_cast<const C &>(C(4, &n)); r = k.v * 10 + n; } return r * 10 + n; }
constexpr int field(bool b) { int n = 0, r = 0; { C c(13, &n); const int &k = b ? static_cast<const C &>(C(5, &n)).v : c.v; r = k * 10 + n; } return r * 10 + n; }
constexpr int comma() { int n = 0, r = 0; { const C &k = (++r, static_cast<const C &>(C(6, &n))); r = k.v * 10 + n; } return r * 10 + n; }
constexpr int member() { int n = 0, r = 0; { const C &k = M{{7, &n}}.m; r = k.v * 10 + n; } return r * 10 + n; }
constexpr int elem() { int n = 0, r = 0; { const C &k = A{{{8, &n}, {9, &n}}}.a[1]; r = k.v * 10 + n; } return r * 10 + n; }
template <int... I> void show() { ((printf("%d ", I)), ...); printf("\n"); }
int main() {
  show<arm(true), arm(false), arms(true), arms(false), field(true), field(false), comma(), member(), elem()>();
  printf("%d %d %d %d %d %d %d %d %d\n", arm(true), arm(false), arms(true), arms(false), field(true), field(false), comma(), member(), elem());
}
