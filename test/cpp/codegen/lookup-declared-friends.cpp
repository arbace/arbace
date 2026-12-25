// A friend declared alone and defined later, by two classes, by each specialization of a class template, a friend template; an enumeration's namespace, its templates and operators.
extern "C" int printf(const char *, ...);
template <class T> struct It {};
// declared a friend alone, defined later; by two classes; in a class template, one function for each specialization
struct S { friend int a(It<S>); friend int b(S, struct S2); }; struct S2 { friend int b(S, S2); friend int c(S2 &); }; int use1() { return a(It<S>{}) + b(S{}, S2{}); } int a(It<S>) { return 5; } int b(S, S2) { return 6; } int c(S2 &) { return 7; }
template <class T> struct W { T t; friend int w1(W *) { return sizeof(T); } friend int w2(const W &); friend int w3(It<W>, int = 4) { return sizeof(T) * 10; } }; int w2(const W<int> &) { return 8; } int w2(const W<char> &) { return 9; }
struct Z { int z; }; template struct W<Z>;
// a friend template declared alone, and defined
struct F { template <class T> friend int f1(It<T>, F); template <class T> friend int f2(It<F>, T) { return 11; } }; template <class T> int f1(It<T>, F) { return 10; }
// an enumeration's namespace: functions and templates, operators
namespace n { enum E { e = 3 }; enum class G { g = 4 }; template <class T> int t1(T) { return 12; } template <class T> int operator<<(G, T) { return 13; } int t2(It<E>) { return 14; } template <class T> int t3(It<T>) { return 15; } template <class T> int t4(T *) { return 16; } struct C {}; typedef int (*Fp)(C); typedef int C::*Mp; template <class T> int t5(T) { return 17; } }
int fc(n::C) { return 0; }
// a set of overloaded functions as the argument; a lambda's
namespace m { struct A {}; int o1(int (*)(A)) { return 18; } } int ov(m::A) { return 0; } int ov(int) { return 0; }
int main() {
  S2 s2; W<int> *p = nullptr; W<char> wc{}; W<int> wi{}; n::E es[2] = {};
  printf("%d %d %d %d\n", use1(), c(s2), w1(p), w2(wc) * 10 + w2(wi)); printf("%d\n", w3(It<W<Z>>{}) + w3(It<W<char>>{}, 1));
  printf("%d %d\n", f1(It<int>{}, F{}), f2(It<F>{}, 1));
  printf("%d %d %d %d %d %d %d\n", t1(n::e), n::G::g << 1, t2(It<n::E>{}), t3(It<n::C *>{}), t4(es), t5((n::Fp)nullptr), t5((n::Mp)nullptr));
  printf("%d\n", o1(ov));
}
