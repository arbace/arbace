// cpp-diff-3-1223: the same where access is granted: nested classes, friend classes, functions and templates, a protected member through
// a derived class, constructors, conversions to a private base; and every way a requirement names a private type.
#include <type_traits>
#include <utility>
extern "C" int printf(const char *, ...);
#define R(...) (requires { __VA_ARGS__; })
namespace nested {
class Out { class In { int k = 1; friend class Out; public: int z = 2;
template <class T> static int see(T t) { return R(t.hid) + 2 * R(typename T::Hid()); } }; int hid = 3; typedef int Hid;
public: template <class T> static int look(T t) { return R(t.k) + 2 * R(t.z); }
static int go() { return look(In()) * 10 + In::see(Out()); }
template <class T> static int via(T t) { auto l = [&](auto x) { return R(x.hid) + 2 * R(x.none); }; return l(t); }
  template <class T> struct Nest { static constexpr int v = R(std::declval<T &>().hid); }; };
void run() { printf("%d %d %d %d\n", Out::go(), Out::via(Out()), Out::Nest<Out>::v, Out::Nest<int>::v); }
}
namespace protected_member {
struct PB { protected: int p = 1; int pf() { return 2; } static int ps; PB() {} public: PB(int) {} }; int PB::ps = 7;
struct PD : PB { PD() {} template <class T> int t1(T t) { return R(t.p) + 2 * R(t.pf()) + 4 * R(T::ps) + 8 * R(this->p) + 16 * R(p)
    + 32 * R(pf()) + 64 * R(PB::ps); } using PB::pf; };
struct PE : PD {}; struct Sib : PB { Sib() {} };
void run() { PD d; PE e; Sib s; printf("%d %d %d\n", d.t1(d), d.t1(e), d.t1(s)); }
}
namespace friend_template {
struct PB { protected: int p = 1; int pf() { return 2; } static int ps; PB() {} public: PB(int) {} }; int PB::ps = 7;
struct PD : PB { PD() {} template <class T> int t1(T t) { return R(t.p) + 2 * R(t.pf()) + 4 * R(T::ps) + 8 * R(this->p) + 16 * R(p)
    + 32 * R(pf()) + 64 * R(PB::ps); } using PB::pf; };
struct PE : PD {}; struct Sib : PB { Sib() {} };
template <class T> class Box { T v; template <class U> friend class Box; public: Box(T x) : v(x) {}
template <class U> auto get(const Box<U> &o) -> decltype(o.v) { return o.v; }
template <class U> int can(const U &o) { return R(o.v); } };
void run() { PD d; Box<int> b(3); Box<long> c(4); printf("%d %d %d\n", (int)b.get(c), b.can(c), b.can(d)); }
}
namespace friends {
class Fr { int q = 1; friend int peek(const Fr &f) { return f.q; } friend int operator<<(int a, const Fr &f) { return a + f.q; }
template <class T> friend struct Peer; };
template <class T> struct Peer { static auto f(T t) -> decltype(t.q) { return t.q; }
template <class U = T> static int g(U u) { return R(u.q); } static constexpr bool c = R(std::declval<T &>().q); };
template <class T> auto noPeer(T t, int) -> decltype(t.q, 1) { return 1; } template <class T> int noPeer(T, long) { return 0; }
void run() { Fr f; printf("%d %d\n", peek(f), 2 << f); printf("%d\n", Peer<Fr>::f(f)); printf("%d\n", Peer<Fr>::g(f));
printf("%d %d\n", (int)Peer<Fr>::c, noPeer(f, 0)); }
}
namespace constructors {
class Ctor { Ctor(int) {} Ctor(const Ctor &) {} public: Ctor() {} static Ctor make() { return Ctor(1); }
template <class T> static int in() { return R(T(1)) + 2 * R(T(std::declval<const T &>())) + 4 * std::is_constructible_v<T, int>; }
template <class T> static int out() { return in<T>(); } };
template <class T> int ctorOut() { return R(T(1)) + 2 * R(T(std::declval<const T &>())) + 4 * R(T()) + 8 * R(new T(1)) + 16 * R(new
    T); }
void run() { printf("%d %d %d\n", Ctor::in<Ctor>(), Ctor::out<Ctor>(), ctorOut<Ctor>()); }
}
namespace conversions {
struct PB { protected: int p = 1; int pf() { return 2; } static int ps; PB() {} public: PB(int) {} }; int PB::ps = 7;
struct PD : PB { PD() {} template <class T> int t1(T t) { return R(t.p) + 2 * R(t.pf()) + 4 * R(T::ps) + 8 * R(this->p) + 16 * R(p)
    + 32 * R(pf()) + 64 * R(PB::ps); } using PB::pf; };
struct PE : PD {}; struct Sib : PB { Sib() {} };
struct Deriv : private PB { Deriv() : PB(1) {} operator int() const { return p; }
template <class T> static int up(T *t) { return R(static_cast<PB *>(t)) + 2 * R(t->pf()) + 4 * R(t->p); } };
void run() { Deriv dd; printf("%d %d %d\n", Deriv::up(&dd), (int)std::is_convertible_v<Deriv *, PB *>, (int)dd); }
}
namespace type_names {
class M { typedef int Ty; using Tz = int; }; template <class T> int f(T o) { return requires { typename T::Ty(); }
+ 2 * requires { typename T::Tz(); } + 4 * requires { typename T::Tz; } + 8 * requires { (typename T::Tz)1; }
+ 16 * requires { sizeof(typename T::Ty); } + 32 * requires { static_cast<typename T::Ty>(1); }
+ 64 * requires { new typename T::Ty; } + 128 * requires { T::Ty(1); } + 256 * requires { typename T::Ty(1); }
+ 512 * requires { typename T::Ty{}; }; }
void run() { printf("%d\n", f(M())); }
}
int main() {
  nested::run(); protected_member::run(); friend_template::run(); friends::run(); constructors::run(); conversions::run();
  type_names::run(); }
