// std: gnu++20
// queue 872: a specifier from a macro that is not the first
#define VIRTUAL virtual
struct B { inline VIRTUAL int f() { return 1; } };
struct D : B { int f() { return 0; } };
int main() { D d; B &b = d; return b.f(); }
