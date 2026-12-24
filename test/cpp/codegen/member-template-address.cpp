// The address of a member function template, and an overloaded name's function chosen by the target type.
extern "C" int printf(const char *, ...);
#define P(...) printf("%d ", (int)(__VA_ARGS__))
#define P4(...) printf("%d %d %d %d\n", __VA_ARGS__)
template <int... N> struct il { static constexpr int n = sizeof...(N); static constexpr int s = (0 + ... + N); };
template <class... T> struct TL { static constexpr int n = sizeof...(T); };
namespace vrid1 {
template<int... N> struct il { static constexpr int s = (0 + ... + N); };
template<class T, class = decltype(&T::f)> char h(int); template<class T> long h(...); template<class T> concept C = requires { &T::f; }; struct A { int f(); }; struct B { int f(); int f(int); }; struct D { static int f(int); }; struct E { template<class T> void f(T); }; struct F { int f; }; struct G { }; void run() { P4(sizeof(h<A>(0)) * 10 + sizeof(h<B>(0)), sizeof(h<D>(0)) * 10 + sizeof(h<E>(0)), sizeof(h<F>(0)) * 10 + sizeof(h<G>(0)), C<A> * 100 + C<D> * 10 + C<G>); }
}
namespace vrid2 {
template<int... N> struct il { static constexpr int s = (0 + ... + N); };
template<class T> struct q { static constexpr int v = 0; }; template<class R, class C, class... X> struct q<R (C::*)(X...)> { static constexpr int v = 1 + sizeof...(X); }; template<class R, class C, class... X> struct q<R (C::*)(X...) const noexcept> { static constexpr int v = 5; }; template<class R, class... X> struct q<R (*)(X...)> { static constexpr int v = 7; }; struct K { int f(int, char); int g() const noexcept; static void s(); template<class T> int t(T); auto a(int x) { return x; } }; template<class T> int u() { return q<decltype(&T::f)>::v * 10 + q<decltype(&T::template t<int>)>::v; } void run() { P4(q<decltype(&K::f)>::v, q<decltype(&K::g)>::v, q<decltype(&K::s)>::v * 10 + q<decltype(&K::a)>::v, u<K>()); }
}
namespace vbg1 {
template<class T, class = decltype(&T::f)> char h(int); template<class T> long h(...); struct B { int f(); int f(int); }; void run() { P4((int)sizeof(h<B>(0)), 0, 0, 0); }
}
namespace vbg2 {
template<class T> struct q { static constexpr int v = 0; }; template<class R, class C, class... X> struct q<R (C::*)(X...)> { static constexpr int v = 1 + sizeof...(X); }; struct K { template<class T> int t(T); template <class T> static int s(T); }; void run() { P4(q<decltype(&K::t<int>)>::v, q<decltype(&K::template t<int>)>::v, 0, 0); }
}
namespace vbh1 {
struct K { int v; template<class T> int t(T x) { return v + x + sizeof(T); } template <class T> static int s(T x) { return x; } int m(int) { return 1; } template <class T> int m(T *) { return 2; } template <int N> int n() const { return N + v; } }; void run() { K k{10}; int (K::*p)(int) = &K::t<int>; P4((k.*p)(1), 0, 0, 0); }
}
namespace vbh2 {
struct K { int v; template<class T> int t(T x) { return v + x + sizeof(T); } template <class T> static int s(T x) { return x; } int m(int) { return 1; } template <class T> int m(T *) { return 2; } template <int N> int n() const { return N + v; } }; void run() { K k{10}; int (K::*p)(int) = &K::t; P4((k.*p)(1), 0, 0, 0); }
}
namespace vbh3 {
struct K { int v; template<class T> int t(T x) { return v + x + sizeof(T); } template <class T> static int s(T x) { return x; } int m(int) { return 1; } template <class T> int m(T *) { return 2; } template <int N> int n() const { return N + v; } }; template <class M> int c(K k, M m) { return (k.*m)(1); } void run() { K k{10}; P4(c(k, &K::t<int>), c(k, &K::t<char>), 0, 0); }
}
namespace vbh4 {
struct K { int v; template<class T> int t(T x) { return v + x + sizeof(T); } template <class T> static int s(T x) { return x; } int m(int) { return 1; } template <class T> int m(T *) { return 2; } template <int N> int n() const { return N + v; } }; void run() { int (*p)(int) = &K::s<int>; int (*q)(int) = &K::s; auto r = &K::s<char>; P4(p(1), q(2), r(3), 0); }
}
namespace vbh5 {
struct K { int v; template<class T> int t(T x) { return v + x + sizeof(T); } template <class T> static int s(T x) { return x; } int m(int) { return 1; } template <class T> int m(T *) { return 2; } template <int N> int n() const { return N + v; } }; void run() { K k{10}; int (K::*p)(int) = &K::m; int (K::*q)(char *) = &K::m; int (K::*r)(char *) = &K::m<char>; P4((k.*p)(1), (k.*q)(0), (k.*r)(0), 0); }
}
namespace vbh7 {
struct K { int v; int m(int x) { return v + x; } int m(char *) { return 2; } int m(int) const { return 3; } static int m(long) { return 4; } }; int g(K k, int (K::*p)(int)) { return (k.*p)(1); } int h(int (*p)(long)) { return p(1); } int o(int (K::*)(char *)) { return 5; } int o(int (*)(int)) { return 6; } void run() { K k{10}; P4(g(k, &K::m), h(&K::m), o(&K::m), 0); }
}
namespace vbi1 {
struct K { int v; template<class T> int t(T x) { return v + x + sizeof(T); } template <class T> static int s(T x) { return x; } int m(int) { return 1; } template <class T> int m(T *) { return 2; } template <int N> int n() const { return N + v; } }; void run() { int (*q)(int) = &K::s; P4(q(2), 0, 0, 0); }
}
namespace vbi2 {
struct K { int v; template<class T> int t(T x) { return v + x + sizeof(T); } template <class T> static int s(T x) { return x; } int m(int) { return 1; } template <class T> int m(T *) { return 2; } template <int N> int n() const { return N + v; } }; void run() { int (*p)(int) = &K::s<int>; auto r = &K::s<char>; P4(p(1), r(3), 0, 0); }
}
namespace vbi3 {
template <class T> int s(T x) { return x; } template <class T> int o(T x) { return x; } int o(int) { return 7; } int c(int (*p)(int)) { return p(3); } template <class F> int d(F f) { return f(4); } void run() { int (*q)(int) = &s; auto r = &s<char>; int (*z)(int) = &o; int (*y)(long) = &o; P4(q(2), r(3), z(1), y(2)); P4(c(&s), c(&s<int>), c(s<int>), d(&s<int>)); P4(d(s<char>), c(&o), d(&o<int>), c(&o<int>)); }
}
namespace vbi4 {
struct K { int v; template<class T> int t(T x) { return v + x + sizeof(T); } template <class T> static int s(T x) { return x; } int m(int) { return 1; } template <class T> int m(T *) { return 2; } template <int N> int n() const { return N + v; } }; void run() { K k{10}; auto p = &K::n<4>; auto q = &K::t<int>; P4((k.*p)(), (k.*q)(2), __is_same(decltype(&K::n<4>), int (K::*)() const), 0); }
}
namespace vbi5 {
int o(int) { return 1; } int o(char) { return 2; } template <class T> int s(T x) { return x; } int s(char) { return 9; } template <class F> int d(F f) { return 100; } int d(int (*f)(int)) { return f(4); } struct K { int m() { return 1; } int m() const { return 2; } template <class T> int t(T) { return 3; } }; template <class F> int e(F) { return 100; } int e(int (K::*f)() const) { K k; return (k.*f)(); } template <class F> int g(F) { return 100; } int g(int (K::*f)(int)) { K k; return (k.*f)(1); } template <class F, class = decltype(F())> int h(F) { return 5; } int h(...) { return 6; } void run() { P4(d(&o), d(&s), e(&K::m), g(&K::t)); P4(d(o), d(s), d(&s<int>), g(&K::t<int>)); }
}
namespace vbj1 {
template <class T> int s(T x) { return x; } int s(char) { return 9; } int d(int (*f)(int)) { return f(4); } void run() { P4(d(s), 0, 0, 0); }
}
namespace vbj2 {
template <class T> int s(T x) { return x; } int s(char) { return 9; } void run() { int (*p)(int) = s; int (&q)(int) = s; P4(p(5), q(6), static_cast<int (*)(int)>(s)(7), ((int (*)(int))s)(8)); }
}
namespace vbj3 {
template <class T> int o(T x) { return x; } int o(int) { return 7; } template <class F> int d(F f) { return f(4); } void run() { P4(d(&o<int>), d(o<int>), 0, 0); }
}
int main() { vrid1::run(); vrid2::run(); vbg1::run(); vbg2::run(); vbh1::run(); vbh2::run(); vbh3::run(); vbh4::run(); vbh5::run(); vbh7::run(); vbi1::run(); vbi2::run(); vbi3::run(); vbi4::run(); vbi5::run(); vbj1::run(); vbj2::run(); vbj3::run(); }
