// Argument-dependent lookup ([basic.lookup.argdep]/3-4): a friend declared alone, found by the parts of an argument's type: template arguments, pointers, functions, members, bases, enclosing classes.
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
  printf("%d %d %d %d\n", P(g(It<S>{})), P(d(It<D>{})), P(g2(It<It<S2>>{})), P(g(It<int>{})) == L);
  printf("%d %d %d %d %d %d %d %d %d %d\n", P(p1(It<P1 *>{})), P(p2(It<P1 &>{})), P(p3(It<P1[3]>{})), P(p4(It<P1(int)>{})), P(p5(It<int(P1)>{})), P(p6(It<int P1::*>{})), P(p7(It<void (P1::*)()>{})), P(p8(It<const P1 *const *>{})), P(q1(It<P2 Q::*>{})), P(q2(It<void (Q::*)(P2)>{})));
  R a[2]; R *p = a; R (*fp)(int) = nullptr; void (R::*mf)() = nullptr;
  printf("%d %d %d %d %d %d %d %d\n", P(r1(p)), P(r2(a)), P(r3(fp)), P(r4(&rf)), P(r5(&R::m)), P(r6(mf)), P(r7(&p)), P(r8(rf)));
  printf("%d %d %d %d\n", P(b1(DI{})), P(b2(DB{})), P(b3(E4{})), P(b4((E4 *)0)));
  printf("%d %d %d %d %d %d\n", P(o1(O::e)), P(o2(It<O::E>{})), P(o3(O::I{})), P(o4(It<O::I>{})), P(o5(O::F::f)), P(o6(O::M<int>{})));
  printf("%d %d %d %d\n", P(u1(Tt<U::M>{})), P(u2(Tt<n1::X>{})), P(v2(Nt<&n2::w>{})), P(v3(Nv<n3::Z, n3::z>{})));
}
