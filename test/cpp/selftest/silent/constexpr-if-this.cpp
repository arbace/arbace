// cpp-ordinary-cures-1225: an if constexpr's condition in a member function, a member template and a lambda: requires-expressions on this->n,
// n and B::n, noexcept, sizeof and decltype (requires { this->n; } had been false there, its this unknown); a parameter's t.n, the control
extern "C" int printf(const char *, ...);
struct N { int n = 6; void g() noexcept {} }; struct E { void g() {} };
template <class B> struct S : B {
  int a() { if constexpr (requires { this->n; }) return 1; else return 0; }
  int b() { if constexpr (requires { B::n; }) return 1; else return 0; }
  int c() { if constexpr (noexcept(this->g())) return 1; else return 0; }
  int d() { if constexpr (sizeof(*this) > 1) return 1; else return 0; }
  int e() { if constexpr (__is_same(decltype(this), S *)) return 1; else return 0; }
  template <class T> int f(T) { if constexpr (requires { this->n; } && sizeof(T) > 1) return 1; else return 0; }
  int l() { return [this] { if constexpr (requires { this->n; }) return 1; else return 0; }(); }
};
template <class T> struct Own { T n; int a() { if constexpr (requires { n; }) return 1; else return 0; } };
struct M { int n; int a() { if constexpr (requires { n; }) return 1; else return 0; } };
template <class T> int g(T t) { if constexpr (requires { t.n; }) return 1; else return 0; }
int main() {
  S<N> s; S<E> z;
  printf("%d%d%d%d%d%d%d%d %d%d%d%d%d%d%d%d %d %d %d%d\n", s.a(), s.b(), s.c(), s.d(), s.e(), s.f(1L), s.f('c'), s.l(), z.a(), z.b(), z.c(), z.d(), z.e(), z.f(1L), z.f('c'), z.l(),
         Own<int>().a(), M().a(), g(N()), g(E()));
}
