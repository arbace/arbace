#include <compare>
enum class A { a }; struct S { A a; bool operator<=>(const S &) const = default; }; int main() { return S{} <=> S{}; }
// error: call to deleted function
