// Member classes defined outside under other names naming themselves and each other: sizeof(D) of V<double> 16, E's f 1 + 160, D's copy's self. Expected: 16 161 1
extern "C" int printf(const char *, ...);
template <class T> struct V { struct D; struct E; };
template <class A> struct V<A>::D { A a; D *self = this; static int sz() { return sizeof(D); } D() {} D(const D &o) : a(o.a), self(this) {} };
template <class B> struct V<B>::E { int f(); };
template <class C> int V<C>::E::f() { return sizeof(E) + sizeof(D) * 10; }
int main() { V<double>::D d1; V<double>::D d2(d1); printf("%d %d %d\n", V<double>::D::sz(), V<double>::E().f(), (int)(d2.self == &d2)); }
