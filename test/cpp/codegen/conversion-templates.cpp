// cpp-shared-ptr-1223: conversion function templates and constructor templates. `explicit`, written in the class alone, holds for the definition
// outside it (`explicit operator T() const` had converted without a cast); of two conversion templates that give one type the more specialized
// is taken, by their return types ([temp.deduct.partial]/3.3): `operator T *()` for a char *, where the first declared had been, silently.
extern "C" int printf(const char *, ...);
namespace a {
namespace n { template <class T> struct W { T t; }; }
template <class V> struct D { V v; template <class T> explicit operator T() const; template <class T> operator T *() const; template <class T> explicit D(n::W<T>); template <class T> D(n::W<T> *); D(V x) : v(x) {} };
template <class V> template <class Q> D<V>::operator Q() const { return (Q)v; } template <class V> template <class Q> D<V>::operator Q *() const { return (Q *)0; }
template <class V> template <class Q> D<V>::D(::a::n::W<Q> w) : v(w.t) {} template <class V> template <class Q> D<V>::D(::a::n::W<Q> *w) : v(w->t) {}
struct E { int v; template <class T> explicit E(n::W<T>); template <class T> E(n::W<T> *); template <class T> explicit constexpr operator T() const; template <class T> operator T *() const; explicit E(int); E() {} };
template <class Q> E::E(n::W<Q> w) : v(w.t) {} template <class Q> E::E(n::W<Q> *w) : v(w->t) {} template <class Q> constexpr E::operator Q() const { return (Q)v; } template <class Q> E::operator Q *() const { return (Q *)0; } E::E(int x) : v(x) {}
int f(D<int>) { return 1; } int f(...) { return 2; } int g(E) { return 1; } int g(...) { return 2; }
void run() { D<int> d{5}; char *q = d; E e(6); char *r = e; n::W<int> w{7}; printf("%d%d %d%d\n", (int)d, q == 0, (int)e, r == 0);
  printf("%d%d%d %d%d%d\n", f(w), f(&w), f(1), g(w), g(&w), g(1)); printf("%d%d %d%d%d %d%d\n", (int)__is_convertible(D<int>, int), (int)__is_convertible(E, int), (int)__is_convertible(n::W<int>, D<int>), (int)__is_convertible(n::W<int> *, D<int>), (int)__is_convertible(n::W<int>, E), (int)__is_constructible(E, n::W<int>), (int)__is_constructible(int, D<int>)); }
}
namespace b {
struct A { int v; template <class T> operator T() const { return T(v); } template <class T> operator T *() const { return (T *)0; } };
struct B { int v; template <class T> operator T() const; template <class T> operator T *() const; }; template <class Q> B::operator Q() const { return Q(v); } template <class Q> B::operator Q *() const { return (Q *)0; }
struct C { int v; template <class T> operator T *() const { return (T *)0; } template <class T> operator T() const { return T(v); } };
void run() { A a{6}; B b{6}; C c{6}; char *p = a, *q = b, *r = c; int i = a, j = b, k = c; printf("%d%d%d %d%d%d\n", p == 0, q == 0, r == 0, i, j, k); }
}
namespace c {
template <class T> concept Big = sizeof(T) > 4; template <class T> struct W { T t; };
struct A { int v; template <class T> operator T() const { return T(v); } template <class T> explicit operator T *() const { return (T *)0; } };
struct B { int v; template <class T> operator T() { return T(v); } template <Big T> operator T() { return T(v + 1); } };
struct C { int v; template <class T> operator T() const { return T(v); } template <class T> operator W<T>() const { return W<T>{T(v + 1)}; } operator short() const { return 40; } template <class T> operator T *() { return (T *)0; } };
void run() { A a{6}; B b{6}; C c{6}; char *p = a; char *q = (char *)a; int i = b; long l = b; W<int> w = c; short s = c; int j = c; char *r = c; printf("%d%d %d%ld %d %d %d %d\n", p == 0, q == 0, i, l, w.t, s, j, r == 0); }
}
int main() { a::run(); b::run(); c::run(); }
