// cpp-override-ref-1225: a function overrides a virtual one of its name, parameters, cv-qualifiers and ref-qualifier ([class.virtual]/2): `r() &&` had taken the slot of `r() &`
extern "C" int printf(const char *, ...);
struct R { virtual int r() & { return 1; } virtual int r() && { return 2; } virtual int c() const & { return 3; } virtual int c() && { return 4; } virtual int v() volatile & { return 5; } virtual int v() const volatile && { return 6; } };
struct A : R { int r() && override { return 12; } int r() & override { return 11; } }; struct B : R { int r() & override { return 21; } int r() && override { return 22; } };
struct C : R { int r() && override { return 32; } }; struct D : R { int r() & override { return 41; } int c() && override { return 44; } }; struct E : C { int r() & override { return 51; } int c() const & override { return 53; } };
struct F : R { int c() & { return 60; } int r() const & { return 61; } int v() & { return 62; } }; struct G : F { int v() volatile & override { return 75; } int v() const volatile && override { return 76; } };
int t(R &r) { return (r.r() * 100 + static_cast<R &&>(r).r()) * 10000 + r.c() * 100 + static_cast<R &&>(r).c(); } int v(R &r) { return r.v() * 100 + static_cast<R &&>(r).v(); }
struct Ab { virtual int f() & = 0; virtual int f() && = 0; }; struct Half : Ab { int f() & override { return 7; } }; struct Whole : Half { int f() && override { return 8; } };
struct Z { virtual int z() { return 9; } virtual Z *self() & { return this; } virtual Z *self() && { return nullptr; } }; struct S : R, Z { long pad = 10; S *self() & override { return this; } int r() && override { return 82; } int c() const & override { return 83; } };
struct V1 : virtual R { int r() & override { return 91; } }; struct V2 : virtual R { int r() && override { return 92; } }; struct V : V1, V2 {};
struct T; struct Q { virtual Q &operator=(const T &) & { printf("Q's "); return *this; } virtual Q &operator=(const T &) && { printf("Q's && "); return *this; } }; struct T : Q { int i = 11; T &operator=(const T &o) & { i = o.i; printf("T's "); return *this; } };
int main() {
  A a; B b; C c; D d; E e; F f; G g; S s; V w1; printf("%d %d %d %d %d %d %d %d %d\n", t(a), t(b), t(c), t(d), t(e), t(f), t(g), t(s), t(w1)); printf("%d %d\n", v(f), v(g));
  Whole w; Ab &h = w; printf("%d%d %d%d%d\n", h.f(), static_cast<Ab &&>(h).f(), __is_abstract(Ab), __is_abstract(Half), __is_abstract(Whole));
  Z &z = s; printf("%d%d%d\n", z.self() == &z, static_cast<Z &&>(z).self() == nullptr, z.z()); T x, y; y.i = 12; Q &q = x; q = y; printf("%d ", x.i); static_cast<Q &&>(q) = y; printf("\n");
}
