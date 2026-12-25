// cpp-adl-off-1225: [basic.lookup.argdep]/1, /3, no argument-dependent lookup: an operator function's name in parentheses
extern "C" int printf(const char *, ...);
namespace N { struct S {}; int operator+(S, int) { return 1; } }
struct Any { template <class T> Any(const T &) {} }; int operator+(Any, int) { return 2; }
int main() { N::S s; printf("%d %d %d\n", (operator+)(s, 1), operator+(s, 1), s + 1); }
