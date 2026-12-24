// cpp-dead-case-1224 (main's review of 765e58b391, b02): a virtual call of a function declared with GNU's noreturn goes on when the
// overrider returns, as g++ 15.2 prints 40 and 43 (clang++ 23 prints 40, status 139: we follow g++). The code generator's call! wrote
// unreachable after every call of a noreturn function, a virtual one too (before 765e58b391 as well). B::f throws; no call runs it.
extern "C" int printf(const char *, ...);
void p(int x) { printf("%d\n", x); }
struct B { __attribute__((noreturn)) virtual void f(); virtual ~B() {} }; void B::f() { throw 1; } struct C : B { void f() override { p(40); } }; void u(B &b) { b.f(); p(43); }
int main() { C c; u(c); }
