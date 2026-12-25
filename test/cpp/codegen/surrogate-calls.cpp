// cpp-loud-1224: an object called through its conversion to a function pointer ([over.call.object]/2): two such conversions, operator() beside them, in a substitution
extern "C" int printf(const char *, ...);
#define P(...) printf("%d %d %d %d\n", __VA_ARGS__)
namespace su1 {
// A class object called through its conversion to a pointer or reference to function, a surrogate call function ([over.call.object]/2):
// one of several by its parameters, a const object's, a base's; the class's own operator() where it is as good.
int five(long x) { return 5 + (int)x; } int two(int, int) { return 2; } int var(const char *, ...) { return 9; } int str(const char *) { return 6; }
typedef int (*P1)(long); typedef int (*P2)(int, int); typedef int (*PV)(const char *, ...); typedef int (&R)(long); typedef int (*PS)(const char *);
struct W { operator P1() const { return five; } };
struct X { operator P1() { return five; } operator P2() { return two; } operator PS() const { return str; } };
struct V { operator PV() const { return var; } }; struct Y { operator R() const { return five; } }; struct Z : W { int k; };
struct O { int operator()(long) const { return 1; } operator P1() const { return five; } };
struct E { explicit operator P2() const { return two; } operator P1() const { return five; } };
template <class F> int call(F f) { return f(1); }
template <class F, class... A> auto pass(const F &f, A... a) -> decltype(f(a...)) { return f(a...); }
void run() {
  W w; const W c{}; X x; Z z{}; printf("%d %d %d %d %d %d\n", w(3), c(4), x(1), x(1, 2), x("s"), z(6));
  printf("%d %d %d %d\n", V()("a", 1, 2.0), Y()(7), O()(1), E()(2)); printf("%d %d %d %d\n", call(w), call(O()), pass(w, 8), pass(x, "q"));
}
}
namespace sa1 {
typedef int (*F1)(int); typedef int (*F2)(const char *); int i1(int x) { return x + 1; } int i2(const char *) { return 9; } struct A { operator F1() const { return i1; } operator F2() const { return i2; } }; struct B { int operator()(double) const { return 1; } operator F1() const { return i1; } operator F2() const { return i2; } }; void run() { A a; B b; P(a(3), a("s"), b(2.5), b("s")); }
}
namespace sa2 {
typedef int (*F1)(long); typedef int (*F2)(short); int i1(long) { return 1; } int i2(short) { return 2; } struct A { operator F1() const { return i1; } operator F2() const { return i2; } }; template <class T> auto t(int) -> decltype(A()(T()), 1) { return 1; } template <class T> int t(...) { return 0; } void run() { P(t<int>(0), t<long>(0), t<short>(0), t<char *>(0)); }
}
int main() { su1::run(); sa1::run(); sa2::run(); }
