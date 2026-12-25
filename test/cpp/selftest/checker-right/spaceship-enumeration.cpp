#include <compare>
enum E { e0, e1 }; struct R { E e; auto operator<=>(const R &) const = default; }; bool f(R x, R y) { return x < y; }
int main() { }
