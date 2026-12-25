// cpp-native-ordinary-1225 (ab604): `const auto &&` keeps its const and is no forwarding reference; it had been read as `auto &&`: 1 1 for 2 2.
// And `auto &`, `auto &&`, `const auto &` of a function's name, refused before as "call of a non-function".
extern "C" int printf(const char *, ...); namespace std { template <class T> T &&mv(T &t) { return static_cast<T &&>(t); } }
int k(const int *) { return 1; } int k(int *) { return 2; } int f(int &) { return 1; } int f(const int &) { return 2; } int fn(int) { return 7; }
struct C { int g() { return 1; } int g() const { return 2; } int g() volatile { return 3; } }; template <class A, class B> constexpr bool same = __is_same(A, B);
int main() {
  const auto &&v = 5; const auto &&c = C(); int a[2] = {}, b[2][3] = {}; const auto &&m = std::mv(a); volatile auto &&w = 6; volatile auto &&vc = C(); const auto &&[p, q] = std::mv(b);
  printf("%d %d %d %d %d %d %d\n", f(v), c.g(), k(m), (int)same<decltype(w), volatile int &&>, vc.g(), k(p), k(q));
  auto &&x = 5; int i = 1; auto &&r = i; const int ci = 2; auto &&cr = ci; const auto &&cm = std::mv(i); auto l = [](const auto &&y) { return f(y); }; printf("%d %d %d %d %d\n", f(x), f(r), f(cr), f(cm), l(3));
  const auto &g = fn; const auto &&h = fn; auto &&t = fn; auto &u = fn; static_assert(same<decltype(g), int (&)(int)> && same<decltype(t), int (&)(int)> && same<decltype(h), int (&&)(int)>); printf("%d %d %d %d\n", g(1), h(1), t(1), u(1));
}
