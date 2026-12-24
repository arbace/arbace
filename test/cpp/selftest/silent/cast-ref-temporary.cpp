// cpp-implicit-copies-1224: a static_cast or a C-style cast to a const lvalue or an rvalue reference to another scalar type, or to a class
// that converts, binds a temporary of the converted value, as the declaration `T r(e);` does; it had bound the operand itself, so that a
// later change of the operand showed (6 for 5), a wider type read past it, and a conversion function was not called. The operand itself
// where no declaration binds one: the same or a related type, a non-const reference, an explicit constructor, an int as an enumeration.
extern "C" int printf(const char *, ...);
void p(long x) { printf("%ld ", x); }
struct C { int v; operator int() const { return v * 2; } };
struct K { int k; K(int i) : k(i + 1) {} };
struct G { int k; explicit G(int i) : k(i + 3) {} };
struct A { int v; };
struct B : A { int w; };
struct V { operator const int &() const { static int s = 3; return s; } };
struct D { int v; D(int x) : v(x) {} ~D() { p(v); } };
struct F { int b : 5; int c; };
enum E { E0, E1 };
enum class S { X, Y };
constexpr int c1(int x) { const long &r = (const long &)x; x = 9; return r; }
static_assert(c1(3) == 3);
template <class T, class U> bool alias(U &u) { return (const void *)&(const T &)u == (const void *)&u; }
void take(const long &l, int &i) { i = 50; p(l); }
int main() {
  int i = 5;
  const unsigned &u = (const unsigned &)i; const long &l = static_cast<const long &>(i); const double &d = (const double &)i; short &&s = (short &&)i;
  i = 6; p(u); p(l); p((long)(d * 10)); p(s); s++; p(i); printf("\n");
  int j = 5; const int &same = (const int &)j; int &&mv = (int &&)j; unsigned &un = (unsigned &)j; j = 7; p(same); p(mv); p(un);
  p(alias<int>(j)); p(alias<const int>(j)); p(alias<unsigned>(j)); p(alias<long>(j)); printf("\n");
  C c{4}; const int &a = (const int &)c; c.v = 1; p(a); p(static_cast<const int &>(c)); p(((const K &)j).k); p(static_cast<K &&>(j).k); p(((const G &)j).k);
  V v; const int &vr = (const int &)v; p(vr); printf("\n");
  B b; b.v = 1; b.w = 2; const A &ar = (const A &)b; b.v = 3; p(ar.v); p(((const B &)ar).w); printf("\n");
  E e = E1; const int &er = (const int &)e; e = E0; p(er); int one = 1; const E &ie = (const E &)one; one = 0; p(ie); S sc = S::Y; const int &sr = (const int &)sc; sc = S::X; p(sr); printf("\n");
  int y = 3, z = 4, *t = &y; const int *const &q = (const int *const &)t; const bool &n = (const bool &)t; t = &z; p(*q); p(n); t = nullptr; p(n);
  int arr[2] = {7, 8}; int *const &r = (int *const &)arr; p(r[1]); printf("\n");
  F f{3, 4}; const int &fb = (const int &)f.b; const long &fc = (const long &)f.c; f.b = 1; f.c = 9; p(fb); p(fc); printf("\n");
  { const D &dr = (const D &)i; p(100); i = 7; p(dr.v); } p(200); (void)(const D &)i; p(300); take((const long &)i, i); printf("\n");
}
