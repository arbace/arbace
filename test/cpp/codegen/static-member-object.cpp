// cpp-requires-1224: the object expression before a static member is evaluated, [expr.ref]/2: `mk().s(1)` had never called mk, nor `gr().E` gr.
extern "C" int printf(const char *, ...);
namespace a {
int n; struct R { int k; R(int k) : k(k) {} R(const R &o) : k(o.k) { n += 100000; } ~R() { n += 10000; } };
struct S { int v; static int s(int a) { return a + 1; } static R mk(int a) { return R(a); } static void z() { n += 7; } static int &ref() { static int q = 4; return q; } template <class T> static T id(T t) { return t; } static constexpr int c() { return 6; } enum { E = 8 }; static S *self() { n += 3; return 0; } ~S() { n += 100; } };
struct D : S { int w; }; S mk() { n++; return S{7}; } S g{3}; D d; S &gr() { n += 10; return g; } D *gp() { n += 1000; return &d; } const S &cr() { n += 20; return g; } int two() { n *= 2; return 2; }
template <class T> int tm(T &t) { return t.s(1) + T().s(2) + gp()->s(3); }
#define P(e) { n = 0; int a = (e); printf("%d %d\n", a, n); }
inline void run() { P(mk().mk(3).k) P((gr().z(), 1)) P((gp()->z(), mk().z(), 2)) P(gr().ref() = 9) P(gr().ref()) P(gr().id(5)) P(gp()->id<char>(65)) P(mk().c()) P(gr().E) P(gr().self()->s(two())) P(cr().s(two())) P(gp()->S::s(1)) P(tm(g))
  { n = 0; { R r = gr().mk(6); printf("%d ", r.k); } printf("%d\n", n); } { n = 0; const R &r = gp()->mk(6); printf("%d %d\n", r.k, n); } P(gr().s(1) ? gr().s(2) : mk().s(3)) P(sizeof(mk().s(1))) }
}
namespace b {
int n; struct S { int v; static int s(int a) { return a + 1; } static int t; int m() { return v; } ~S() { n += 100; } }; int S::t = 5; S mk() { n++; return S{7}; } S g{3}; S &gr() { n += 10; return g; } S *gp() { n += 1000; return &g; }
inline void run() { int a = mk().s(1); printf("%d %d\n", a, n); n = 0; a = gr().s(2); printf("%d %d\n", a, n); n = 0; a = gp()->s(3); printf("%d %d\n", a, n); n = 0; a = mk().t; printf("%d %d\n", a, n); n = 0; a = (*gp()).s(gr().s(1)); printf("%d %d\n", a, n);
  n = 0; a = noexcept(mk().s(1)); printf("%d %d\n", a, n); }
}
namespace c {
int n; struct S { int v; static int s(int a) { return a + 1; } static int t; int m() { return v; } ~S() { n += 100; } }; int S::t = 5; S mk() { n++; return S{7}; } S g{3}; S &gr() { n += 10; return g; } S *gp() { n += 1000; return &g; }
inline void run() { n = 0; int (*f)(int) = mk().s; printf("%d %d\n", f(1), n); }
}
// (the address of a template-id named through an object)
namespace tid {
int n; struct S { static int s(int x) { return x; } template <int I> static int g() { return I; } template <class T> static int h(T t) { return t + 40; } static int o(int) { return 5; } static int o(long) { return 6; } }; S gs; S &gr() { n += 10; return gs; } S mk() { n += 100; return S(); } S *gp() { n += 1000; return &gs; }
#define PT(...) { n = 0; int r = 0; __VA_ARGS__ printf("%d %d\n", r, n); }
inline void run() {
  PT(auto f = &gr().g<3>; r = f();) PT(auto f = gr().g<4>; r = f();) PT(int (*f)() = &gr().g<5>; r = f();) PT(auto f = &mk().s; r = f(7);) PT(auto f = &gp()->g<8>; r = f();) PT(auto f = &gs.g<9>; r = f();)
  PT(auto *f = &gr().h<int>; r = f(1);) PT(int (*f)(int) = &gr().h<int>; r = f(2);)
}
}
int main() { tid::run(); a::run(); b::run(); c::run(); }
