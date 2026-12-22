// std: gnu++20
// queue 872: a declared name from a macro: its specifiers
#define NAMEF(n) n
struct B { virtual int NAMEF(f)() { return 1; } };
struct D : B { int f() { return 0; } };
int main() { D d; B &b = d; return b.f(); }
