// cpp-atom-memo-1224, from its reading: a judgement about a class not finished yet that no key names (W's constructor template takes Tag,
// whose type, member or pointer names B): the answer before B's definition had stayed after it, 8 8 for 8 1. b2 to b4: a braced list's
// literal 0 converts to a pointer, 1 does not; the answer for {0} had been taken for {1}, "ambiguous".
extern "C" int printf(const char *, ...);
namespace d1 {
struct B; struct Tag { using type = B; }; struct W { template<class T, int = sizeof(typename T::type)> W(T) {} }; char f(W); long f(...); using R1 = decltype(f(Tag{})); struct B { int x; }; using R2 = decltype(f(Tag{})); inline void run() { printf("%d %d\n", (int)sizeof(R1), (int)sizeof(R2)); }
}
namespace d2 {
struct B; struct Tag { using type = B; }; template<class T> T *dv(); struct W { template<class T, class = decltype(dv<typename T::type>()->x)> W(T) {} }; char f(W); long f(...); using R1 = decltype(f(Tag{})); struct B { int x; }; using R2 = decltype(f(Tag{})); inline void run() { printf("%d %d\n", (int)sizeof(R1), (int)sizeof(R2)); }
}
namespace d3 {
struct B; struct Tag { using type = B; }; template<class T> T dv(); struct A { int v; }; struct W { template<class T, class = decltype(static_cast<A *>(dv<typename T::type *>()))> W(T) {} }; char f(W); long f(...); using R1 = decltype(f(Tag{})); struct B : A { int x; }; using R2 = decltype(f(Tag{})); inline void run() { printf("%d %d\n", (int)sizeof(R1), (int)sizeof(R2)); }
}
namespace d4 {
struct B; struct Tag { B *p; }; int g(Tag, int *); struct A { }; int h(A *); struct W { template<class T, class = decltype(h(((T *)0)->p))> W(T) {} }; char f(W); long f(...); using R1 = decltype(f(Tag{})); struct B : A { int x; }; using R2 = decltype(f(Tag{})); inline void run() { printf("%d %d\n", (int)sizeof(R1), (int)sizeof(R2)); }
}
namespace d5 {
struct B; struct Tag { using type = B; }; struct C { template<class T, int = sizeof(typename T::type)> operator T() const { return T(); } }; char f(Tag); long f(...); using R1 = decltype(f(C{})); struct B { int x; }; using R2 = decltype(f(C{})); inline void run() { printf("%d %d\n", (int)sizeof(R1), (int)sizeof(R2)); }
}
namespace e3 {
template<class T> T &&dv();
struct B; struct Tag { B *p; operator B *() const; }; struct A { }; struct V { template<class T, class = decltype(static_cast<A *>(dv<T>().p))> V(const T &) {} }; char f(V); long f(...); using R1 = decltype(f(Tag{})); struct B : A { int x; }; using R2 = decltype(f(Tag{}));
inline void run() { printf("%d %d\n", (int)sizeof(R1), (int)sizeof(R2)); }
}
namespace e7 {
template<class T> T &&dv();
struct O; struct In { struct N; O *o; }; struct V { template<class T, class = decltype(dv<T>().o->k)> V(T) {} }; char f(V); long f(...); struct O { using R0 = decltype(f(In{})); int k; }; using R1 = O::R0; using R2 = decltype(f(In{}));
inline void run() { printf("%d %d\n", (int)sizeof(R1), (int)sizeof(R2)); }
}
namespace b2 {
struct P { P(int *) {} }; struct Q { Q(int, int = 0) {} }; int g(P) { return 1; } int f(P) { return 2; } int f(Q) { return 3; } int a = g({0}); inline void run() { printf("%d %d\n", a, f({1})); }
}
namespace b3 {
struct P { P(char) {} P(int *) {} }; struct Q { Q(long) {} }; struct U { U(int *, int) {} }; struct V { V(int, int) {} }; int g(U) { return 1; } int f(U) { return 2; } int f(V) { return 3; } int a = g({0, 0}); inline void run() { printf("%d %d\n", a, f({1, 0})); }
}
namespace b4 {
struct U { U(int *, int) {} }; struct V { V(int, int) {} }; int g(U) { return 1; } int f(U) { return 2; } int f(V) { return 3; } inline void run() { int r = f({1, 0}); printf("%d %d\n", r, g({0, 0})); }
}
int main() { d1::run(); d2::run(); d3::run(); d4::run(); d5::run(); e3::run(); e7::run(); b2::run(); b3::run(); b4::run(); }
