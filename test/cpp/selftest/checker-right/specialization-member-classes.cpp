// cpp-owed-3-1225: classes declared in an explicit specialization alone, named and defined through it, and a partial specialization of a member
// template for two partial specializations of its class (g++ 15.2 and clang++ 23 take it; refused by us before)
template <class T> struct A { int k; }; template <> struct A<long> { struct C { int z; }; static const int q = 3; enum E { e1 }; template <class U> struct M { U u; }; typedef int I; };
template <class T> struct A<T *> { struct W { T t; }; };
int g = (int)sizeof(A<long>::C); int h = sizeof(A<long>::C *) + sizeof(A<long>::q) + alignof(A<long>::C); int i = (A<long>::I)3.5; int j = (A<long>::q) + 3; int l = sizeof(A<long>::M<int>);
int k = sizeof(A<char *>::W); A<long>::C *pc = (A<long>::C *)0; bool b = noexcept(A<long>::C()); auto x = static_cast<A<long>::E>(0); void f() { A<long>::C(); try { } catch (A<long>::C &) { } if (A<long>::C *p = 0) { } }
template <class T> struct A3 { int k; }; template <> struct A3<long> { struct C { struct D; }; }; struct A3<long>::C::D { int z[5]; int f(); };
int A3<long>::C::D::f() { return z[1]; }
template <class T> struct A2 { int k; }; template <> struct A2<long> { struct D; }; struct A2<long>::D { int z[5]; int f(); }; int A2<long>::D::f() { return z[1]; }
template <class T, class U> struct A6 { template <class P> struct B6 { int x; }; }; template <class T> struct A6<T, int> { template <class P> struct B6 { int x[2]; }; };
template <class T> template <class P> struct A6<T, int>::B6<P *> { T c[3]; }; template <class T, class U> template <class P> struct A6<T, U>::B6<P *> { U c[5]; };
