// cpp-loud-1224: references to functions as members, whose assignment operator is deleted; decltype of a function template's one specialization; a class template's member typedef of a function type declares a function; the address of a variadic function template
extern "C" int printf(const char *, ...);
#define P(...) printf("%d %d %d %d\n", __VA_ARGS__)
namespace kh2 {
int pf(int x) { return x + 1; } typedef int F(int); struct S { F &r; int n; }; struct T { S s; F &q; }; void run() { S s{pf, 2}; S a[2] = {{pf, 3}, {*pf, 4}}; T t = {{pf, 5}, pf}; P(s.r(1), a[1].r(2), t.s.r(3), t.q(4) + t.s.n); }
}
namespace kh3 {
struct A { int &r; int n; }; struct B { A a; }; struct C { const int c; }; struct D { int (&f)(int); };
template <class T> concept ca = requires(T a, const T &b) { a = b; }; template <class T> concept ma = requires(T a) { a = static_cast<T &&>(a); };
template <class T> concept cc = requires(const T &b) { T(b); };
int pf(int x) { return x; }
void run() { int x = 1; A a{x, 2}, b = a; D d{pf}, e(d); printf("%d %d %d %d %d %d %d %d %d\n", ca<A>, ca<B>, ca<C>, ca<D>, ma<A>, ma<D>, cc<D>, b.r + a.n, e.f(4)); }
}
namespace kh5 {
template <class T> long k(T) { return 2; } template <class T, int N = 3> int g(T *, T) noexcept { return N; }
template <class A, class B> constexpr bool sm = false; template <class A> constexpr bool sm<A, A> = true;
struct S { template <class T> static T m(T x) { return x; } };
void run() {
  decltype(k<int>) *p = k<int>; decltype(g<char>) *q = g<char>; decltype(S::m<short>) *r = S::m<short>;
  printf("%d %d %d\n", (int)p(1), q(nullptr, 'a'), r(7));
  printf("%d %d %d\n", sm<decltype(k<int>), long(int)>, sm<decltype(g<char>), int(char *, char) noexcept>, sm<decltype(S::m<short>), short(short)>);
}
}
namespace kj2 {
template <class... T> int vp(T... t) { return (0 + ... + (int)t) * 10 + (int)sizeof...(T); }
template <class R, class... T> R vr(T *...t) { return R((0 + ... + (int)*t)); }
template <class T, class U> int tu(T t, U u) { return (int)sizeof(T) * 10 + (int)sizeof(U); }
struct S { template <class... T> static int st(T...) { return (int)sizeof...(T); } template <class... T> int m(T...) { return 5 + (int)sizeof...(T); } };
int take(int (*p)(int, char, long)) { return p(1, 2, 3); }
void run() {
  int (*a)(int, char) = &vp<int>; int (*b)(int) = &vp<int>; int (*c)() = &vp<>; int (*d)(int, char) = vp<int>;
  long (*e)(int *, char *) = &vr<long>; int (*f)(int, long) = &tu<int>; int (*g)(short, char) = tu<>; int (S::*h)(int, int) = &S::m<int>;
  int x = 3; char y = 4; S s;
  P(a(1, 2), b(3), c(), d(4, 5)); P((int)e(&x, &y), f(1, 2), g(1, 2), (s.*h)(1, 2));
  int (*i)(int, char, long) = &S::st<int, char>; P(i(1, 2, 3), take(&vp<int>), take(vp<int, char>), 0);
}
}
namespace kj3 {
template <class T> struct Q { typedef T type(T, T); using t3 = int(int); typedef T *pt(T *); template <class U> using al = T(U); struct In { typedef T it(T); }; };
typedef Q<int> QI; Q<int>::type a; QI::type b; Q<char>::t3 c; Q<int>::pt d; Q<int>::al<long> e; Q<long>::In::it f; extern QI::type g;
struct S { Q<int>::type m; static QI::type s; virtual Q<int>::type v; int k; };
int a(int x, int y) { return x - y; } int b(int x, int y) { return x * y; } int c(int x) { return x; } int *d(int *p) { return p + 1; } int e(long q) { return (int)q + 7; } long f(long q) { return q * 2; } int g(int x, int) { return x; }
int S::m(int x, int y) { return x + y + k; } int S::s(int x, int y) { return x % y; } int S::v(int x, int) { return x * k; }
void run() { Q<int>::type h; int ar[2] = {3, 4}; S s; s.k = 5; P(a(9, 4), b(3, 4), c(6), *d(ar)); P(e(3), (int)f(4), g(8, 1), s.m(1, 2)); P(S::s(9, 5), s.v(3, 0), h(6, 2), 0); }
int h(int x, int y) { return x / y; }
}
namespace kj4 {
template <class... T> int vp(T... t) { return (0 + ... + (int)t) * 10 + (int)sizeof...(T); }
void run() { int (*a)(int, char) = &vp<int>; int (*c)(int, long) = &vp; int (*b)(int) = vp; P(a(1, 2), b(3), c(1, 1), 0); }
}
int main() { kh2::run(); kh3::run(); kh5::run(); kj2::run(); kj3::run(); kj4::run(); }
