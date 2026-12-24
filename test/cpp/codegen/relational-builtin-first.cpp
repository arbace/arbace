// cpp-requires-1224: a built-in relational operator goes before a rewritten <=>, [over.match.best.general]/2.8, for enumerations; a user's
// operator<=> of an enumeration and an int is better by its first operand; classes' and orderings' comparisons beside them.
// The two compilers differ on `f1 < f2` of an enumeration with a user's operator<=>(F, F): g++'s built-in here, clang++ takes the user's.
#include <compare>
extern "C" int printf(const char *, ...);
enum E { e1, e2 }; enum class F { f1, f2 }; enum { cap = 15 }; int log_ = 0;
constexpr std::strong_ordering operator<=>(F a, F b) { return (int)b <=> (int)a; } struct S { int v; std::strong_ordering operator<=>(const S &o) const { log_++; return v <=> o.v; } };
enum G { g1, g2 }; constexpr std::strong_ordering operator<=>(G a, int b) { return b <=> (int)a; }
struct T { int v; friend std::strong_ordering operator<=>(const T &a, int b) { log_ += 10; return a.v <=> b; } }; struct C { int v; operator int() const { return v; } };
int main() { unsigned long n = 20; E e = e1; S s{1}, t{2}; T x{3}; C c{4}, d{5}; std::strong_ordering o = 1 <=> 2;
  printf("%d%d%d%d ", n > cap, n < cap, e < e2, e >= e2); printf("%d%d%d%d ", F::f1 < F::f2, F::f1 > F::f2, F::f1 <= F::f1, F::f2 >= F::f1); printf("%d%d%d%d ", s < t, s > t, s <= t, t >= s);
  printf("%d%d%d%d ", x < 4, 4 < x, 3 <= x, x >= 9); printf("%d%d%d ", c < d, c > 4, 9 >= d); printf("%d%d%d%d %d\n", o < 0, 0 < o, o >= 0, 0 >= o, log_); printf("%d%d%d%d\n", g1 < 1, g2 > 0, g1 < g2, 0 < g2); }
