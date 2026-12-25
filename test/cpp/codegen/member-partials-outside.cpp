// cpp-owed-3-1225: a partial specialization of a member template defined outside its class template, `struct A<T>::B<P *> {...}`, its members
// outside too, and the member class of an explicit specialization, `struct A<long>::C {...}` ([temp.mem]/1, [temp.expl.spec]/5)
extern "C" int printf(const char *, ...);
namespace f1 {
template <class T> struct A { template <class P> struct B { int x; }; };
template <class T> template <class P> struct A<T>::B<P *> { char c; };
void run() { printf("%d %d\n", (int)sizeof(A<int>::B<int *>), (int)sizeof(A<int>::B<int>)); }
}
namespace f2 {
template <class T> struct A { template <class P> struct B { int f() { return 1; } static int s; }; };
template <class T> template <class P> struct A<T>::B<P *> { P c[2]; T t; int f(); static int s; template <class Q> int g(Q); struct In; };
template <class T> template <class P> int A<T>::B<P *>::f() { return sizeof(P) + 10 * sizeof(T); }
template <class T> template <class P> int A<T>::B<P *>::s = sizeof(P) + 20 * sizeof(T);
template <class T> template <class P> template <class Q> int A<T>::B<P *>::g(Q) { return sizeof(Q) + 100 * sizeof(T); }
template <class T> template <class P> struct A<T>::B<P *>::In { T t[3]; P p; };
void run() { A<short>::B<long *> b; printf("%d %d %d %d %d\n", (int)sizeof b, b.f(), b.s, b.g(1), (int)sizeof(A<short>::B<long *>::In)); printf("%d\n", A<short>::B<long>().f()); }
}
namespace f3 {
template <class T> struct A { template <class P> struct B { int x; }; };
template <class X> template <class Y> struct A<X>::B<Y *> { X c[3]; Y d; int f(); };
template <class U> template <class V> int A<U>::B<V *>::f() { return sizeof(V) + 10 * sizeof(U); }
int T = 1; void run() { A<short>::B<char *> b; printf("%d %d\n", (int)sizeof b, b.f()); }
}
namespace f4 {
template <class T> struct A { int k; }; template <> struct A<long> { struct C; static int f(C *); C *p; };
struct A<long>::C { int z[3]; }; int A<long>::f(C *c) { return c->z[1]; }
void run() { A<long>::C c{{1, 2, 3}}; printf("%d %d\n", (int)sizeof(A<long>::C), A<long>::f(&c)); }
}
namespace f5 {
template <class T> struct A { int k; }; template <> struct A<long> { struct C { struct D; union V; }; static int n; }; struct A<long>::C::D { int z[5]; int f(); }; union A<long>::C::V { char c; short s; }; int A<long>::n = 4; int A<long>::C::D::f() { return z[1]; }
namespace m { template <class T> struct B { int k; }; template <> struct B<char> { struct C; C *p; int g(); }; } struct m::B<char>::C { int a, b; }; int m::B<char>::g() { return p->b; }
void run() { A<long>::C::D d{{1, 2}}; m::B<char>::C c{3, 4}; m::B<char> b{&c}; printf("%d %d %d %d %d\n", (int)sizeof(A<long>::C::D), (int)sizeof(A<long>::C::V), A<long>::n, d.f(), b.g()); }
}
namespace f6 {
template <class T> struct A { template <class P> struct B { int x; }; };
template <> template <class P> struct A<char>::B { char c[7]; }; template <> template <class P> struct A<char>::B<P *> { char c[9]; }; template <> template <> struct A<int>::B<int> { char c[11]; };
void run() { printf("%d %d %d %d %d\n", (int)sizeof(A<char>::B<int>), (int)sizeof(A<char>::B<int *>), (int)sizeof(A<int>::B<int>), (int)sizeof(A<int>::B<char>), (int)sizeof(A<int>::B<int *>)); }
}
namespace f7 {
template <class T> struct A { template <class P> struct B { int x; }; struct M { template <class P, int N> struct B; }; };
template <class T> template <class P, int N> struct A<T>::M::B { char c[N]; }; template <class T> template <class P> struct A<T>::M::B<P, 3> { T c[5]; };
template <class T> template <class P> struct A<T>::B<P *>; template <class T> template <class P> struct A<T>::B<P *> { T c[2]; }; template <class T> template <class P> struct A<T>::B<P **> { T c[4]; };
void run() { printf("%d %d %d %d\n", (int)sizeof(A<short>::M::B<int, 3>), (int)sizeof(A<short>::M::B<int, 4>), (int)sizeof(A<short>::B<int *>), (int)sizeof(A<short>::B<int **>)); }
}
namespace f8 {
template <class T, class U> struct A { template <class P> struct B { int x; }; }; template <class T> struct A<T, int> { template <class P> struct B { int x[2]; }; struct K; };
template <class T> template <class P> struct A<T, int>::B<P *> { T c[3]; }; template <class T, class U> template <class P> struct A<T, U>::B<P *> { U c[5]; }; template <class T> struct A<T, int>::K { T t[7]; };
void run() { printf("%d %d %d\n", (int)sizeof(A<short, int>::B<int *>), (int)sizeof(A<short, char>::B<int *>), (int)sizeof(A<short, int>::K)); }
}
namespace fz {
template <class T> struct A { template <class P> struct B { int x; }; template <class P> struct B<P &> { int y; template <class Q> int h(Q); struct N; }; };
template <class T> template <class P> template <class Q> int A<T>::B<P &>::h(Q) { return sizeof(Q) + 10 * sizeof(P) + 100 * sizeof(T); } template <class X> template <class Y> struct A<X>::B<Y &>::N { X a[3]; Y b; };
A<char>::B<int &> z; template <class T> template <class P> struct A<T>::B<P *> { template <class Q> int g(Q); }; template <class U> template <class V> template <class W> int A<U>::B<V *>::g(W) { return sizeof(W) + 10 * sizeof(V) + 100 * sizeof(U); }
void run() { A<short>::B<int &> b; A<short>::B<int *> c; printf("%d %d %d %d\n", b.h('c'), (int)sizeof(A<short>::B<char &>::N), c.g(1l), z.h(1)); }
}
int main() { f1::run(); f2::run(); f3::run(); f4::run(); f5::run(); f6::run(); f7::run(); f8::run(); fz::run(); }
