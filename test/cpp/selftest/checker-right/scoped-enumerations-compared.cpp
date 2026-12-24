#include <compare>
enum class A : unsigned char { a, b }; enum E { e }; struct S { A a; E e; auto operator<=>(const S &) const = default; }; bool operator==(A a, int i) { return int(a) == i; }
constexpr bool operator<(A a, E e) { return true; }
int main() { S s{}, t{}; const A c = A::b; volatile A v = A::a; bool q = s < t, r = c == A::b, u = v != A::a, w = A::a == 0, x = A::a < e, y = e < 1, z = e == 0.5; A &rr = s.a; return (rr <=> c) < 0; }
