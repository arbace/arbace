// cpp-diff-2-1223: conversions of pointers and pointers to members ranked against each other, [over.ics.rank]/3.2, qualifiers at any level,
// an array's at its elements, noexcept; their composite types; and an ambiguous base, in a requirement and in an overload.
extern "C" int printf(const char *, ...);
namespace any_level {
int f(const int *const *const &) { return 1; } int f(int *const *const &) { return 2; }
template <class T> int g(T) { return 1; } template <class T> int g(T *) { return 2; }
template <class T> int g(T *const *) { return 3; } template <class T> int g(const T *const *) { return 4; }
void run() { int k = 0, *p = &k, **pp = &p; int *const *pcp = pp; printf("%d %d\n", f(pp), g(pcp)); }
}
namespace level {
int f(int *const *) { return 1; } int f(const int *const *) { return 2; }
void run() { int k = 0, *p = &k, **pp = &p; printf("%d\n", f(pp)); }
}
namespace member {
struct A { int x; };
int f(int A::*) { return 1; } int f(const int A::*) { return 2; }
void run() { printf("%d\n", f(&A::x)); }
}
namespace noexcept_member {
struct A { int f() noexcept { return 1; } };
int f(int (A::*)()) { return 1; } int f(int (A::*)() noexcept) { return 2; }
void run() { int (A::*m)() noexcept = &A::f; printf("%d\n", f(m)); }
}
namespace deduced {
struct A { int x; }; int A::*ma = &A::x; int a3[3]; int (*pa)[3] = &a3; const int (*cpa)[3] = &a3;
template <class T> int g6(const T A::*) { return 1; } int g6(...) { return 2; }
template <class T, class C> int g7(const T C::*) { return 1; } int g7(...) { return 2; }
template <class T> int g4(T (*)[3]) { return 1; } template <class T> int g4(const T (*)[3]) { return 2; }
template <class T> int g5(const T (*)[3]) { return 1; } int g5(...) { return 2; }
template <class T> int g8(T (*)[]) { return 1; } int g8(...) { return 2; }
template <class T> int g9(const T (&)[3]) { return 1; } int g9(...) { return 2; }
template <class T> int g10(T (*)[3]) { return 1; } template <class T> int g10(T (*)[]) { return 2; }
void run() { printf("%d %d\n", g6(ma), g7(ma)); printf("%d\n", g4(pa)); printf("%d\n", g4(cpa));
printf("%d %d %d %d %d\n", g5(pa), g5(cpa), g8(pa), g8(cpa), g9(a3)); printf("%d\n", g10(pa)); }
}
namespace composite {
struct A { int x; int *p; }; struct M { int y; }; int *A::*apx = &A::p; const int *A::*acpx; int A::*ax = &A::x;
void run() { printf("%d\n", apx == acpx); }
}
namespace conditional {
struct A { int x; int *p; }; struct M { int y; }; int *A::*apx = &A::p; const int *A::*acpx; int A::*ax = &A::x;
void run() { auto c = true ? apx : acpx; printf("%d\n", c == nullptr); }
}
namespace cast {
struct A { int x; int *p; }; struct M { int y; }; int *A::*apx = &A::p; const int *A::*acpx; int A::*ax = &A::x;
void run() { const int *A::*z = (const int *A::*)apx; printf("%d\n", z == apx); }
}
namespace other_class {
struct A { int x; int *p; }; struct M { int y; }; int *A::*apx = &A::p; const int *A::*acpx; int A::*ax = &A::x;
void run() { int M::*z = (int M::*)ax; printf("%d\n", z == nullptr); }
}
namespace added_const {
struct A { int x; int *p; }; struct M { int y; }; int *A::*apx = &A::p; const int *A::*acpx; int A::*ax = &A::x;
void run() { const int *const A::*z = apx; printf("%d\n", z == apx); }
}
namespace ambiguous_base {
struct A { int x; }; struct A1 : A {}; struct A2 : A {}; struct M : A1, A2 {}; template <class T> int c1(...) { return 0; }
template <class T> auto c1(T *t) -> decltype((A *)nullptr == t, static_cast<A *>(t), 1) { return 1; }
template <class T> bool q1(T t) { return requires { [](A *) {}(t); }; }
template <class T> bool q2(T &t) { return requires { [](const A &) {}(t); }; }
template <class T> bool q3(T t) { return requires { static_cast<A *>(t); }; }
template <class T> bool q4(T &t) { return requires { static_cast<A &>(t); }; }
template <class T> bool q5(T t, A *a) { return requires { a = t; }; } template <class T> bool q6(T &t) { return requires { t.x; }; }
template <class T> bool q7(T t, A *a) { return requires { static_cast<T>(a); }; }
template <class T> bool q8(T t, A *a) { return requires { (T)a; }; }
template <class T> bool q10(T t, A *a) { return requires { (A *)t; } + 2 * requires { a == t; } + 4 * requires { true ? a : t; }; }
int f(int *&&) { return 1; } int f(...) { return 2; } int g(const int *&&) { return 1; } int g(const int *const &) { return 2; }
void run() { M m; A1 a; printf("%d%d%d%d%d%d%d%d%d\n", q1(&m), q2(m), q3(&m), q4(m), q5(&m, &a), q6(m), q7(&m, &a), q8(&m, &a),
    q10(&m, &a)); printf("%d%d%d%d%d%d%d%d%d\n", q1(&a), q2(a), q3(&a), q4(a), q5(&a, &a), q6(a), q7(&a, &a), q8(&a, &a), q10(&a,
    &a)); int k = 0, *p = &k; printf("%d %d %d %d\n", f(p), f(&k), g(p), g(&k)); printf("%d %d\n", c1<A1>(&a), c1<M>(&m)); }
}
namespace object_operand { // an object that converts to a pointer, subscripted and deleted
struct P { int *p; operator int *() const { return p; } };
void run() {
  int a[3] = {4, 5, 6}; P c{a}; printf("%d %d\n", c[1], 2[c]); c[2] = 9; printf("%d\n", a[2]);
  P d{new int(3)}; printf("%d\n", *d); delete d;
}
}
int main() {
  any_level::run(); level::run(); member::run(); noexcept_member::run(); deduced::run(); composite::run(); conditional::run();
  cast::run(); other_class::run(); added_const::run(); ambiguous_base::run(); object_operand::run(); }
