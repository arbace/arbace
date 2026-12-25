extern "C" int printf(const char *, ...);
// cpp-small-loud-1225: a function is an lvalue whatever names it, and an rvalue reference to function binds it ([dcl.init.ref]/5.3.1); an lvalue reference is preferred ([over.ics.rank]/3.2.4)
int two(int x) { return 2 * x; } int thr(int x) noexcept { return 3 * x; } int a(int (&&f)(int)) { return f(1); } int b(int (&&f)(int)) { return a(f); } template <class F> int c(F &&f) { return a(static_cast<F &&>(f)); }
int o(int (&)(int)) { return 1; } int o(int (&&)(int)) { return 2; } int p(int (&&)(int)) { return 3; } int p(int (*)(int)) { return 4; } int q(int (&&)(int)) { return 5; } int q(bool) { return 6; } int u(int (&&)(int)) { return 7; } int u(...) { return 8; }
struct S { int (&&f)(int); int g() { return a(f); } }; int (&&r())(int) { return two; } template <class T> T &&fw(T &x) { return static_cast<T &&>(x); } int (*vp)(int) = two;
int main() {
  int (&&g)(int) = two; int (&h)(int) = g; int (&&i)(int) = h; int (&&j)(int) = *vp; int (&&k)(int) = r();
  printf("%d %d %d %d %d %d %d %d\n", b(two), c(two), a(g), a(*vp), i(2), j(3), k(4), S{two}.g());
  printf("%d %d %d %d %d %d\n", o(two), o(g), o(r()), q(g), u(g), u(*vp)); printf("%d %d %d %d\n", a(r()), a(fw(two)), a(true ? two : g), (int)(&g == two));
  int (&&l)(int) = thr; printf("%d %d\n", l(1), u(thr));
}
