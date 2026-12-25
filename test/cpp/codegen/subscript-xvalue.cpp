// cpp-subscript-xvalue-1224: an element of an array that is an xvalue or a prvalue, a prvalue's member array or a moved one, is an xvalue, [expr.sub]/2
// (CWG 1213): it chooses f(T &&), binds T &&, and is moved from; an lvalue array's stays an lvalue, a pointer's too. g++'s and clang++'s output
extern "C" int printf(const char *, ...); struct T { int k; T(int i) : k(i) { printf("+%d ", k); } T(const T &o) : k(o.k + 100) { printf("c%d ", k); } T(T &&o) : k(o.k + 200) { printf("m%d ", k); } ~T() { printf("-%d ", k); } };
struct M { T m; T a[2]; T b[2][2]; }; struct I { int a[3]; const int c[2]; int *p; }; template <class T> T &&mv(T &t) { return static_cast<T &&>(t); } template <class T, class U> constexpr bool same = false; template <class T> constexpr bool same<T, T> = true;
int cat(T &&) { return 1; } int cat(const T &&) { return 2; } int cat(const T &) { return 3; } int cat(T &) { return 4; } int ci(int &&) { return 1; } int ci(const int &&) { return 2; } int ci(const int &) { return 3; } int ci(int &) { return 4; } using A3 = int[3]; template <class U> int fw(U &&) { return same<U, U &>; }
M mm() { return M{T(1), {T(2), T(3)}, {{T(4), T(5)}, {T(6), T(7)}}}; } int n9 = 9; I ii() { return I{{1, 2, 3}, {4, 5}, &n9}; }
int main() {
  printf("%d ", cat(mm().a[1])); printf("%d ", cat(1[mm().a])); printf("%d ", cat(mm().b[1][0])); printf("\n"); M m = mm(); const M &cm = m; printf("\n%d%d%d%d%d%d ", cat(m.a[0]), cat(mv(m).a[0]), cat(mv(cm).a[0]), cat(mv(m.a)[1]), cat((&m)->a[1]), cat(mv(m).b[0][1])); printf("\n");
  { T &&r = mm().a[1]; printf("r%d ", r.k); } { T v = mm().a[0]; printf("v%d ", v.k); } { T w = mv(m).a[0]; const T &q = m.a[1]; printf("w%d q%d ", w.k, q.k); } { const T &y = n9 ? mm().a[1] : m.m; printf("y%d ", y.k); } printf("\n");
  I i = ii(); printf("%d%d%d%d%d%d%d%d ", ci(ii().a[1]), ci(ii().c[1]), ci(ii().p[0]), ci(i.a[2]), ci(mv(i).a[0]), ci(A3{1, 2, 3}[1]), fw(ii().a[0]), fw(i.a[0])); printf("%d%d%d%d ", same<decltype((ii().a[0])), int &&>, same<decltype((i.a[0])), int &>, same<decltype((mv(i).c[0])), const int &&>, same<decltype(("ab"[0])), const char &>); int s = ii().a[2] + A3{4, 5, 6}[1] + ii().c[0]; printf("%d\n", s);
}
