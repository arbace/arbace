// cpp-diff-3-1223: access where a program asks, [class.access.base]/5 with [temp.deduct.general]/8: a private or protected member, base or
// member type named in a requires-expression, a signature or a trait is ill-formed there, but not in the class, its friends or derived classes.
#include <type_traits>
#include <utility>
extern "C" int printf(const char *, ...);
struct A { int x = 1; int f() { return 1; } static int s; static int sf() { return 2; }
bool operator<(const A &) const { return true; } }; int A::s = 3;
struct P : private A { int y = 2; using A::f; }; struct Q : protected A { int y = 2; }; struct D : A { int y = 4; };
struct QQ : Q { template <class T> static int in(T *q, A *a); };
class M {
  int m = 1; void g() {} static int st; static int sg() { return 1; } typedef int Ty; enum { en = 3 }; M(int, int) {}
  int operator+(int) { return 1; } operator int *() { return nullptr; }
  M &operator=(int) { return *this; }
protected:
  int pm = 2; void pg() {}
public:
  int pub = 5; M() {}
  template <class T> static int inside(T &t);
  template <class T> auto sig(T t) -> decltype(t.m, 1) { return t.m; } int sig(...) { return 0; }
  template <class T> friend int friendly(T &t);
  template <class T> friend auto fsig(T t) -> decltype(t.m, 1);
  friend struct Buddy;
};
int M::st = 4;
struct MD : M { template <class T, class U> static int derived(T &t, U &u); };
class Dt { ~Dt() {} public: Dt() {} };
#define R(...) (requires { __VA_ARGS__; })
#define BASE(p, a, pr, ap, mp, ma) \
  printf("%d%d%d%d%d%d%d%d ", R(ap = &pr), R(p{} , static_cast<A *>(&pr)), R(static_cast<p *>(ap)), R((A *)&pr), R((p *)ap), R(a \
  = pr), R(static_cast<A &>(pr)), R((A &)pr)); \
  printf("%d%d%d%d%d%d%d ", R(&pr == ap), R(ap < &pr), R(b ? ap : &pr), R(b ? a : pr), R(pr < a), R(a < pr), R(&pr - ap)); \
  printf("%d%d%d%d%d%d ", R(pr.x), R(pr.f()), R((&pr)->x), R(p::s), R(p::sf()), R(pr.y)); \
  printf("%d%d%d%d%d%d\n", R(mp = ma), R(static_cast<int p::*>(ma)), R(static_cast<int A::*>(mp)), R((int A::*)mp), R(pr.*ma), \
  R(mp == ma))
template <class PP> void bases(PP pr, bool b) { A a; A *ap = &a; int PP::*mp = nullptr; int A::*ma = nullptr;
BASE(PP, a, pr, ap, mp, ma); }
#define MEM(T, o) printf("%d%d%d%d%d%d%d%d%d%d%d%d%d%d\n", R(o.m), R(o.g()), R(T::st), R(T::sg()), R(typename T::Ty()), R(T::en), \
  R(T(1, 2)), R(o + 1), R(*o), R(o = 1), R(&T::m), R(&T::g), R(o.pm), R(o.pub))
template <class T> void outside(T &o) { MEM(T, o); }
template <class T> int M::inside(T &o) { MEM(T, o); return 0; }
template <class T> int friendly(T &o) { MEM(T, o); return 0; }
struct Buddy { template <class T> static int in(T &o) { MEM(T, o); return 0; } };
template <class T, class U> int MD::derived(T &o, U &u) { MEM(T, o); printf("%d%d%d%d\n", R(o.pm), R(u.pm), R(u.pg()), R(u.m));
return 0; }
template <class T> auto fsig(T t) -> decltype(t.m, 1) { return t.m; } int fsig(...) { return 0; }
template <class T> auto osig(T t) -> decltype(t.m, 1) { return 1; } int osig(...) { return 0; }
template <class T> int QQ::in(T *q, A *a) { return R(a = q) + 2 * R(q->x) + 4 * R(static_cast<A &>(*q)); }
template <class T, class = void> struct hasTy : std::false_type {};
template <class T> struct hasTy<T, std::void_t<typename T::Ty>> : std::true_type {};
template <class T, class = void> struct hasM : std::false_type {};
template <class T> struct hasM<T, std::void_t<decltype(std::declval<T &>().m)>> : std::true_type {};
int pick(A *) { return 1; } int pick(...) { return 2; } template <class T> int call(T *p) { if constexpr (R(pick(p))) return 1;
else return 0; }
int main(int n, char **) {
  bool b = n > 0; bases(P(), b); bases(Q(), b); bases(D(), b); M m; MD md; outside(m); M::inside(m); friendly(m); Buddy::in(m);
  MD::derived(m, md); outside(md); M::inside(md);
  printf("%d%d%d%d\n", m.sig(m), fsig(m), osig(m), osig(0)); QQ q; Q q0; A a; printf("%d %d\n", QQ::in(&q, &a), QQ::in(&q0, &a));
  printf("%d%d%d%d\n", (int)hasTy<M>::value, (int)hasTy<A>::value, (int)hasM<M>::value, (int)hasM<MD>::value);
  P p; D d; printf("%d%d%d\n", call(&p), call(&d), call(&a));
  printf("%d%d%d%d%d%d%d%d\n", std::is_convertible_v<P *, A *>, std::is_convertible_v<D *, A *>, std::is_base_of_v<A, P>,
      std::is_constructible_v<M, int, int>, std::is_assignable_v<M &, int>, std::is_convertible_v<M, int *>,
      std::is_destructible_v<Dt>, std::is_constructible_v<Dt>);
}
