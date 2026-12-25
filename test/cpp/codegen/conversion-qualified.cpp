// cpp-owed-1224: conversion functions to a type qualified from the global scope, `operator ::n::bag<T>()`, declared, defined outside, called by name
extern "C" int printf(const char *, ...);
namespace n { struct X { int v; }; template <class T> struct bag { T v; }; }
struct A { operator ::n::X() const { return {3}; } operator ::n::bag<char> *() { return 0; } explicit operator ::n::bag<int>() const; template <class T> operator ::n::bag<T *>() { return {nullptr}; } };
A::operator ::n::bag<int>() const { return {5}; }
template <class T> struct B { operator ::n::bag<T>(); }; template <class T> B<T>::operator ::n::bag<T>() { return {T(9)}; }
int main() { A a; ::n::X x = a; ::n::bag<int> b(a); ::n::bag<char> *c = a; ::n::bag<long *> d = a; ::n::bag<short> e = B<short>(); printf("%d %d %d %d %d %d\n", x.v, b.v, !c, !d.v, e.v, a.operator ::n::X().v); }
