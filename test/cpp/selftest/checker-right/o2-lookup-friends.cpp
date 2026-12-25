// a friend declared alone is a candidate by argument-dependent lookup, its class associated by any part of an argument's type
extern "C" int printf(const char *, ...);
template <class T> struct It {};
long g(...);
struct S { friend char g(It<S>); };
struct D { friend char d(It<D>) { return 1; } }; long d(...);
// nested two deep
struct S2 { friend char g2(It<It<S2>>); }; long g2(...);
// parts of the argument's type
struct P1 { friend char p1(It<P1 *>); friend char p2(It<P1 &>); friend char p3(It<P1[3]>); friend char p4(It<P1(int)>); friend char p5(It<int(P1)>); friend char p6(It<int P1::*>); friend char p7(It<void (P1::*)()>); friend char p8(It<const P1 *const *>); };
long p1(...); long p2(...); long p3(...); long p4(...); long p5(...); long p6(...); long p7(...); long p8(...);
struct Q { }; struct P2 { friend char q1(It<P2 Q::*>); friend char q2(It<void (Q::*)(P2)>); }; long q1(...); long q2(...);
// and of the arguments themselves
struct R { friend char r1(R *); friend char r2(R (&)[2]); friend char r3(R (*)(int)); friend char r4(int (*)(R)); friend char r5(int R::*); friend char r6(void (R::*)()); friend char r7(R **); friend char r8(int (&)(R)); int m; void f(); };
long r1(...); long r2(...); long r3(...); long r4(...); long r5(...); long r6(...); long r7(...); long r8(...); int rf(R); 
// a base's friend, and that of a base's argument
struct B { friend char b1(It<B>); friend char b2(const B &); }; struct DB : B {}; struct DI : It<B> {}; long b1(...); long b2(...); struct B3 { friend char b3(const It<B3> &); friend char b4(struct E4 *); }; struct E3 : B3 {}; struct E4 : It<E3> {}; long b3(...); long b4(...);
// an enumeration's class, a member class's
struct O { enum E { e }; enum class F { f }; struct I {}; template <class T> struct M {}; friend char o1(E); friend char o2(It<E>); friend char o3(I); friend char o4(It<I>); friend char o5(F); friend char o6(M<int>); }; long o1(...); long o2(...); long o3(...); long o4(...); long o5(...); long o6(...);
// a template template argument: its class, and its namespace
template <template <class> class> struct Tt {}; struct U { template <class> struct M {}; friend char u1(Tt<M>); }; long u1(...); namespace n1 { template <class> struct X {}; char u2(Tt<X>); } long u2(...);
// a value adds nothing
struct V { int k; friend char v1(...); }; template <auto> struct Nt {}; V vv; long v1(long, ...); namespace n2 { struct W { int k; }; extern W w; char v2(Nt<&w>); } long v2(...); template <class T, T v> struct Nv {}; namespace n3 { enum Z { z }; char v3(Nv<Z, z>); } long v3(...);
#define P(x) (int)sizeof(x)
#define L (int)sizeof(long)
int main() {

  static_assert((P(g(It<S>{}))) == 1);
  static_assert((P(d(It<D>{}))) == 1);
  static_assert((P(g2(It<It<S2>>{}))) == 1);
  static_assert((P(g(It<int>{})) == L) == 1);
  static_assert((P(p1(It<P1 *>{}))) == 1);
  static_assert((P(p2(It<P1 &>{}))) == 1);
  static_assert((P(p3(It<P1[3]>{}))) == 1);
  static_assert((P(p4(It<P1(int)>{}))) == 1);
  static_assert((P(p5(It<int(P1)>{}))) == 1);
  static_assert((P(p6(It<int P1::*>{}))) == 1);
  static_assert((P(p7(It<void (P1::*)()>{}))) == 1);
  static_assert((P(p8(It<const P1 *const *>{}))) == 1);
  static_assert((P(q1(It<P2 Q::*>{}))) == 1);
  static_assert((P(q2(It<void (Q::*)(P2)>{}))) == 1);
  R a[2]; R *p = a; R (*fp)(int) = nullptr; void (R::*mf)() = nullptr;
  static_assert((P(r1(p))) == 1);
  static_assert((P(r2(a))) == 1);
  static_assert((P(r3(fp))) == 1);
  static_assert((P(r4(&rf))) == 1);
  static_assert((P(r5(&R::m))) == 1);
  static_assert((P(r6(mf))) == 1);
  static_assert((P(r7(&p))) == 1);
  static_assert((P(r8(rf))) == 1);
  static_assert((P(b1(DI{}))) == 8);
  static_assert((P(b2(DB{}))) == 1);
  static_assert((P(b3(E4{}))) == 8);
  static_assert((P(b4((E4 *)0))) == 8);
  static_assert((P(o1(O::e))) == 1);
  static_assert((P(o2(It<O::E>{}))) == 1);
  static_assert((P(o3(O::I{}))) == 1);
  static_assert((P(o4(It<O::I>{}))) == 1);
  static_assert((P(o5(O::F::f))) == 1);
  static_assert((P(o6(O::M<int>{}))) == 1);
  static_assert((P(u1(Tt<U::M>{}))) == 1);
  static_assert((P(u2(Tt<n1::X>{}))) == 1);
  static_assert((P(v2(Nt<&n2::w>{}))) == 8);
  static_assert((P(v3(Nv<n3::Z, n3::z>{}))) == 1);
}
