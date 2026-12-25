// cpp-assign-value-1225: a conversion function overrides a base's virtual one to the same type ([class.virtual]/2, [class.conv.fct]/6), `virtual` and `override` written or not:
// one without `virtual` had overridden none, and a call through the base ran the base's
extern "C" int printf(const char *, ...); template <class M> long slot(M m) { long v[2]; __builtin_memcpy(v, &m, sizeof v); return v[0] & 1 ? v[0] / 8 : -1; }
using I = int; struct T { int t; }; typedef struct T Tt; enum E { e0, e5 = 5 };
struct B { virtual operator int() { return 1; } virtual operator long() const { return 2; } virtual int m() { return 3; } virtual operator B *() { return nullptr; } virtual operator bool() const { return false; } };
struct D : B { operator I() override { return 11; } operator long() const { return 12; } explicit operator bool() const override { return true; } }; struct Dv : B { virtual operator int() override { return 21; } virtual operator long() const override { return 22; } };
struct Dd : D { operator int() override { return 31; } int m() override { return 33; } }; struct Nc : B { operator int() const { return 41; } operator long() { return 42; } operator D *() { return nullptr; } operator const B *() { return this; } virtual void last() {} };
struct Y { virtual operator int() = 0; virtual operator Tt() const & = 0; virtual operator E() && = 0; }; struct Z : Y { operator int() { return 51; } operator T() const & { return {52}; } operator E() && { return e5; } };
struct P { long pad = 1; virtual int p() { return 60; } virtual operator int() { return 61; } }; struct Q { long pad = 2; virtual operator int() { return 62; } virtual operator T() { return {63}; } }; struct Two : P, Q { operator int() override { return 64; } }; struct Two2 : P, Q { operator T() override { return {65}; } }; struct Vb : virtual Q { operator int() override { return 66; } operator T() override { return {67}; } };
template <class X> struct Tb { virtual operator X() { return X(); } }; template <class X> struct Td : Tb<X> { operator X() { return X(7); } };
int c(B &b) { return (int)b * 1000 + (int)b.operator long() * 10 + b.m(); } int i(B &b) { int k = b; return k; } int y(Y &y) { return (int)y * 10000 + static_cast<const Y &>(y).operator T().t * 100 + static_cast<Y &&>(y).operator E(); }
int main() {
  B b; D d; Dv v; Dd f; Nc n; printf("%d %d %d %d %d %d\n", c(b), c(d), c(v), c(f), c(n), i(d) + i(f)); B &r = d; printf("%d%d %d\n", r ? 1 : 0, b ? 1 : 0, static_cast<B &>(n).operator B *() == nullptr);
  Z z; printf("%d\n", y(z)); Two t; Two2 u; Vb w; P &p = t; Q &q = t, &s = u, &x = w; printf("%d %d %d %d %d %d %d\n", (int)p, (int)q, (int)static_cast<P &>(u), (int)s, s.operator T().t, (int)x, x.operator T().t);
  Td<int> a; Td<double> g; printf("%d %g\n", (int)static_cast<Tb<int> &>(a), (double)static_cast<Tb<double> &>(g)); printf("%d%d%d%d\n", __is_abstract(Y), __is_abstract(Z), __is_convertible(Y &, int), __is_abstract(Two));
  printf("%ld %ld %ld %ld\n", slot(&B::operator int), slot(&D::operator int), slot(&Nc::last), slot(&Two::operator int));
}
