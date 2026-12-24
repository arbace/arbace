// Members of a partial specialization defined outside it, their qualifier written through a macro, as <vector>'s
// hash<_GLIBCXX_STD_C::vector<bool, _Alloc>>::operator(), which the primary template's instances had been given.
// Its output is g++ 15.2's.
extern "C" int printf(const char *, ...);
#define STD c
namespace c { template <class T, class A> struct cv { }; }
template <class T> struct hs { int g() const { return 1; } template <class U> int m(U) const { return 1; } };
template <class A> struct hs<c::cv<bool, A>> { int g() const; template <class U> int m(U) const; static int s; hs(int); hs() {} int k = 0; ~hs(); struct in { int q(); }; };
template <class A> int hs<STD::cv<bool, A>>::g() const { return 2; }
template <class A> int hs<STD::cv<bool, A>>::s = 7;
template <class A> hs<STD::cv<bool, A>>::hs(int x) : k(x) {}
template <class A> hs<STD::cv<bool, A>>::~hs() { k = 0; }
template <class A> int hs<c::cv<bool, A>>::in::q() { return 9; }
template <class A> template <class U> int hs<STD::cv<bool, A>>::m(U) const { return sizeof(U) + sizeof(A); }
template <class... T> struct pk { int g(); }; template <class... T> int pk<T...>::g() { return sizeof...(T); }
template <class A, class... T> struct pk<A *, T...> { int g(); }; template <class A, class... T> int pk<A *, T...>::g() { return 10 + sizeof...(T); }
namespace n { template <class T> struct V {}; template <class T> struct W { int f(); }; template <class T> struct W<V<T>> { int f(); }; }
template <class T> int n::W<n::V<T>>::f() { return 2; }
template <class T> int n::W<T>::f() { return 1; }
template <class T> using al = T;
template <class T, class U> struct Q { int f(); template <class X> int g(X); };
template <class T, class U> int Q<T, al<U>>::f() { return 3; }
template <class T, class U> template <class X> int Q<al<T>, U>::g(X) { return sizeof(X); }
int main() { printf("%d%d %d%d\n", n::W<n::V<int>>().f(), n::W<int>().f(), Q<int, char>().f(), Q<int, char>().g(1)); hs<int> h; hs<c::cv<bool, long>> k(5); hs<c::cv<int, long>> m; decltype(k)::in i; pk<int, char> p; pk<int *, char, long> r; printf("%d%d%d%d%d%d %d%d%d%d %d %d\n", h.g(), k.g(), m.g(), k.s, k.k, i.q(), h.m('c'), k.m('c'), m.m('c'), k.m(1L), p.g(), r.g()); }
