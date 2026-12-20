// std: gnu++20
// queue 872: an unnamed union's const from a macro
#define CONST const
int g(int &) { return 1; }
int g(const int &) { return 0; }
struct S { mutable int z; CONST union { int a; float b; }; S() : a(0) {} };
int main() { S s; return g(s.a); }
