extern "C" int printf(const char *, ...);
// cpp-hidden-friend-1225: a function (template) declared by a friend declaration alone is argument-dependent lookup's only: a qualified name, &n::f, a
// using-declaration, a using-directive's lookup took A's f(A, long), 20, for n's f(A, int)
namespace n { int f(struct A, int); struct A { friend int f(A, long) { return 20; } template <class Q> friend int t(Q, long) { return 21; } friend int g(A) { return 22; } }; int f(A, int) { return 10; } template <class T> int t(T, int) { return 11; } }
int g(...) { return 12; } namespace p { using namespace n; int g(...) { return 13; } }
namespace u { using n::f; using n::t; int r(n::A a) { return (f)(a, 1L); } }
template <class T> int k(T a) { return n::f(a, 1L) + n::t(a, 1L); } template <class T> int k2(T a) { return f(a, 1L) + t(a, 1L); }
int main() { n::A a; printf("%d %d %d %d\n", u::f(a, 1L), u::t(a, 1L), p::f(a, 1L), p::t(a, 1L)); int (*fp)(n::A, int) = &n::f; auto fq = &n::f; auto tp = &n::t<n::A>; printf("%d %d %d\n", fp(a, 1), fq(a, 1L), tp(a, 1L));
  printf("%d %d %d %d %d\n", f(a, 1L), t(a, 1L), g(a), ::g(a), p::g(a)); printf("%d %d\n", k(a), k2(a)); }
