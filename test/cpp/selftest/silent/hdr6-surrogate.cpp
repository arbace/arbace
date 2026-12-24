// cpp-headers-6-1224: an object called through its conversion to a pointer or a reference to function, the surrogate call functions
// of [over.call.object]/2-3: one conversion, two told apart by the argument (int, char), an operator() beside one (its member taken,
// the argument a long), a base's, and in a template. Main's l1 (the limits census), <cstdio> left out; g++ 15.2's and clang++ 23's
// output, alike (main's run, 2026-12-24; main's l1 leaves out `m(3)`, which g++ takes by operator()(long) and clang++ calls
// ambiguous). Before: "no operator()"
extern "C" int printf(const char *, ...);
using F = int (*)(int); using G = int (*)(char); using H = int (&)(int);
int t(int x) { return x + 1; } int u(char) { return 9; }
struct B { operator F() const { return t; } };
struct R { operator H() const { return t; } };
struct D { operator F() const { return t; } operator G() const { return u; } };
struct M { operator F() const { return t; } int operator()(long) const { return 7; } };
struct E : B {};
template <class T> int call(T f) { return f(3); }
int main() {
  B b; R r; D d; M m; E e; auto l = [](int x) { return x * 2; };
  printf("%d pointer\n%d reference\n%d two, int\n%d two, char\n", b(3), r(3), d(3), d('c'));
  printf("%d beside operator(), long\n%d inherited\n%d in a template\n%d lambda\n", m(3L), e(3), call(b), call(l));
}
