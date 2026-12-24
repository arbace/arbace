extern "C" int printf(const char *, ...);
#define P(...) printf("%d ", (int)(__VA_ARGS__))
#define NL printf("\n")
using sz = decltype(sizeof 0);
// (where g++ 15.2 and clang++ 23 differ, `new` of a class whose operator delete or destructor is not accessible, nothing is asked: SPEC 51)
// a class with friend functions, asked by a concept or a variable template, which are nobody's friend
template <class T> concept x = requires(T t) { t.p; };
template <class T> concept fx = requires(T t) { t.f(); };
template <class T> concept tx = requires { typename T::ty; };
template <class T> constexpr bool vx = requires(T t) { t.p; };
template <class T> constexpr bool vf = requires { T::s(); };
template <class T> struct cx { static constexpr bool v = requires(T t) { t.p; }; };
class F1 { int p; void f(); using ty = int; static void s(); friend void g(F1); public: static bool in() { return requires(F1 t) { t.p; }; } };
class F2 { int p; void f(); using ty = int; static void s(); template <class T> friend bool asks(T); template <class T> friend bool asksc(T); template <class T> requires (requires(T t) { t.p; }) friend int cons(T); };
class F3 { int p; void f(); using ty = int; static void s(); friend struct cx<F3>; };
template <class T> bool asks(T) { return requires(T t) { t.p; }; }
template <class T> bool asksc(T) { return x<T>; }
template <class T> bool other(T) { return requires(T t) { t.p; }; }
template <class T> requires (requires(T t) { t.p; }) int cons(T) { return 1; }
int cons(...) { return 2; }
template <class T> requires x<T> int consc(T) { return 1; }
int consc(...) { return 2; }
template <class T> auto tr(T t) -> decltype(t.p, 1) { return 1; }
int tr(...) { return 2; }
class F4 { int p; template <class T> friend auto tr(T t) -> decltype(t.p, 1); };
struct F5 : private F1 { friend void h(); };
// allocation and deallocation functions
template <class T> concept nw = requires { new T; };
template <class T> concept na = requires { new T[2]; };
template <class T> concept np = requires(void *q) { new (q) T; };
template <class T> concept dl = requires(T *t) { delete t; };
template <class T> concept da = requires(T *t) { delete[] t; };
template <class T> concept ds = requires(T t) { t.~T(); };
template <class T> concept gd = requires(T *t) { ::delete t; };
class N1 { void *operator new(sz); };
class N2 { void *operator new[](sz); };
class N3 { void operator delete(void *); };
class N4 { void operator delete[](void *); };
class N5 { ~N5(); };
struct N6 { ~N6() = delete; };
struct N7 { void operator delete(void *) = delete; };
struct N8 { void *operator new(sz) = delete; };
struct N9 { int a; };
class Na { void *operator new(sz, void *); };
struct Nb { protected: ~Nb(); };
struct Nc : Nb { static bool in() { return requires(Nc *c) { delete c; }; } };
class Nd { Nd(); };
struct Ne : N1 {}; struct Nf : private N9 { using N9::a; };
class Ng { void operator delete(void *); public: virtual ~Ng(); };
// enumerators and types through a private base
struct E0 { enum { A, B }; enum class S { C }; static constexpr int k = 3; };
class E1 : E0 {}; class E2 : E0 { public: using E0::A; }; struct E3 : protected E0 { static bool in() { return requires { E3::A; }; } }; struct E4 : E0 {}; class E5 { enum { A }; }; struct E6 : E1 {};
template <class T> concept en = requires { T::A; };
template <class T> concept eo = requires(T t) { t.A; };
template <class T> concept es = requires { T::S::C; };
template <class T> concept ek = requires { T::k; };
int main() {
  P(fx<F1>); P(tx<F1>); P(vx<F1>); P(vf<F1>); P(cx<F1>::v); P(F1::in()); NL;
  P(x<F2>); P(fx<F2>); P(tx<F2>); P(vx<F2>); P(vf<F2>); P(cx<F2>::v); P(asks(F2())); P(asksc(F2())); P(other(F2())); P(cons(F2())); P(consc(F2())); NL;
  P(x<F3>); P(fx<F3>); P(tx<F3>); P(vx<F3>); P(vf<F3>); P(cx<F3>::v); P(tr(F4())); P(tr(F1())); P(x<F5>); P(fx<F5>); NL;
#define N(T) P(nw<T>); P(na<T>); P(np<T>); P(dl<T>); P(da<T>); P(ds<T>); P(gd<T>); NL
  N(N1); N(N2); N(N8); N(N9); N(Na); N(Nc); N(Nd); N(Ne);
#undef N
#define N(T) P(dl<T>); P(da<T>); P(ds<T>); P(gd<T>); NL
  N(N3); N(N4); N(N5); N(N6); N(N7); N(Nb); N(int); N(int *); P(Nc::in()); NL;
  P(nw<const int>); P(nw<int[2]>); P(nw<N1[2]>); P(nw<N2[2]>); P(dl<int()>); P(dl<const N9>); NL;
#define E(T) P(en<T>); P(eo<T>); P(es<T>); P(ek<T>)
  E(E0); E(E1); E(E2); E(E3); E(E4); E(E5); E(E6); P(E3::in()); NL;
}
