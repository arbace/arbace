// cpp-owed-4-1225 joined with cpp-lookup-late-2-1225: a function that an associated class declares a friend is seen by argument-dependent lookup from there on, [basic.lookup.argdep]/4.3, though its namespace declares it after the call (refused, "unknown name a"); the overloads declared after are not. g++ 15.2's and clang++ 23's output
extern "C" int printf(const char *, ...);
template <class T> struct It { int k = 0; };
namespace N {
struct S { friend int a(It<S>); friend int b(S, long); template <class T> friend int t(It<S>, T); friend S operator+(S, int); int v = 0; };
int b(...) { return 9; }
int f1() { return a(It<S>{}); } int f2() { return b(S{}, 1); } int f3() { return t(It<S>{}, 1); } int f4() { return (S{} + 1).v; }
template <class T> int g1() { return a(It<S>{}) * 10 + b(S{}, 1); } template <class T> int g2(T x) { return b(S{}, x); }
struct L; int f5(L &l); struct L { friend int c(L &); }; int f5(L &l) { return c(l); }
int a(It<S>) { return 5; } int b(S, long) { return 6; } int b(S, int) { return 7; } template <class T> int t(It<S>, T) { return 8; } template <class T> int t(It<S>, T *) { return 1; } S operator+(S s, int i) { s.v = 30 + i; return s; } S operator+(S s, short i) { return s; } int c(L &) { return 4; }
}
int main() { N::L l; printf("%d %d %d %d %d %d %d\n", N::f1(), N::f2(), N::f3(), N::f4(), N::f5(l), N::g1<int>(), N::g2(1)); }
