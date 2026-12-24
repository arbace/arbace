// cpp-diff-3-1223: an object of a derived class where its base is asked for, by value, by reference, copied or assigned: one base
// subobject, accessible, or the requirement and the trait are false ([class.access.base]/4, [class.member.lookup]).
extern "C" int printf(const char *, ...);
struct A { int x = 1; }; struct B : A {}; struct P : private A {}; struct A1 : A {}; struct A2 : A {}; struct M : A1, A2 {};
struct W { A a; W(const A &q) : a(q) {} }; struct C { C(A &&) {} };
void f(const A &) {} void g(A) {} void h(A &&) {} template <class T> T &&dv(); void el(...) {}
#define P1(...) printf("%d", (int)(__VA_ARGS__))
template <class T> void t() { P1(__is_constructible(A, T)); P1(__is_constructible(A, T &)); P1(__is_constructible(A, const T &));
P1(__is_convertible(T, A)); P1(__is_convertible(T &, A)); P1(__is_convertible(T, A &&)); P1(__is_constructible(const A &, T));
P1(__is_convertible(T *, A *)); P1(__is_constructible(W, T)); P1(__is_convertible(T, W)); P1(__is_constructible(C, T));
P1(__is_assignable(A &, T)); P1(__is_assignable(A &, T &)); printf(" ");
 P1(requires { A(dv<T>()); }); P1(requires(T t) { A(t); }); P1(requires(T t) { f(t); }); P1(requires(T t) { g(t); });
 P1(requires { g(dv<T>()); }); P1(requires { h(dv<T>()); }); P1(requires(T t) { A{t}; }); P1(requires(T t) { new A(t); });
 P1(requires(T t) { static_cast<A>(t); }); P1(requires(T t) { static_cast<const A &>(t); }); P1(requires(T t) { (A)t; });
 P1(requires(T t, A a) { a = t; }); P1(requires(T t) { W(t); }); P1(requires(T t) { W{t}; });
 P1(requires(T t, bool b, A a) { b ? a : t; }); P1(requires(T t) { el(t); }); printf("\n"); }
int main() { t<A>(); t<B>(); t<P>(); t<M>(); }
