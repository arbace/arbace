// std: gnu++20
// queue 872: explicit specializations, each kind of argument
// text: {:template 1}
enum class E { a, b }; enum U { ua, ub };
int g; void h() { } struct S { int m; };
template<E e> struct A {}; template<> struct A<E::b> {};
template<U e> struct B {}; template<> struct B<ub> {};
template<unsigned n> struct C {}; template<> struct C<0xFFFFFFFFu> {}; template<> struct C<sizeof(int)> {};
template<char c> struct D {}; template<> struct D<'a'> {}; template<> struct D<'\xff'> {};
template<int *p> struct F {}; template<> struct F<&g> {}; template<> struct F<nullptr> {};
template<void (*p)()> struct G {}; template<> struct G<h> {};
template<int S::*p> struct H {}; template<> struct H<&S::m> {};
template<auto v> struct I {}; template<> struct I<true> {}; template<> struct I<'a'> {}; template<> struct I<E::a> {}; template<> struct I<3L> {};
template<bool... b> struct J {}; template<> struct J<true, false, true> {};
template<class T, T v> struct K {}; template<> struct K<bool, true> {}; template<> struct K<long, 5> {};
constexpr int N = 4; template<int n> struct L {}; template<> struct L<N + 1> {}; template<> struct L<-1> {};
template<template<class> class T> struct M {}; template<class> struct Q {}; template<> struct M<Q> {};
template<class T> struct R {}; template<> struct R<const unsigned long *> {}; template<> struct R<int(int)> {}; template<> struct R<decltype(g)> {};
int main() { return 0; }
