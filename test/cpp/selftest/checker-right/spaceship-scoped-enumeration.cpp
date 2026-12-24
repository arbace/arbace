#include <compare>
enum class S { a, b }; struct R { S s; auto operator<=>(const R &) const = default; }; bool f(R x, R y) { return x < y; }
int main() { }
