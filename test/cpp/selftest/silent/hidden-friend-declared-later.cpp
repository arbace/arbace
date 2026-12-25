extern "C" int printf(const char *, ...);
// cpp-hidden-friend-1225: a using-directive's lookup; a friend is ordinary lookup's from its namespace's own declaration on; a block's using-declaration; an inline namespace
int f(...) { return 10; } int g(...) { return 11; } int h(...) { return 12; }
namespace n { struct A { friend int f(A) { return 20; } friend int f(int) { return 21; } friend int g(int) { return 22; } }; struct B { operator A() { return A(); } friend int h(A) { return 23; } }; }
using namespace n; int early() { return g(1); }
namespace n { int g(int); } int late() { return g(1); }
namespace m { inline namespace v { struct C { friend int j(C, long) { return 24; } }; } int j(C, int) { return 13; } }
int main() { A a; B b; printf("%d %d %d %d %d %d\n", f(a), f(1), g(1), early(), late(), h(b)); { using n::g; printf("%d\n", g(1)); } m::C c; printf("%d %d\n", j(c, 1L), m::j(c, 1L)); }
