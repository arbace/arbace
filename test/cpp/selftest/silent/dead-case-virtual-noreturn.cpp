// cpp-dead-case-1224 (main's review of 765e58b391, b01): a virtual call of a function declared [[noreturn]] goes on when the
// overrider returns. g++ 15.2 and clang++ 23 print 40 and 43. 765e58b391 saw [[noreturn]], and the code generator's call! wrote
// unreachable after every call of a noreturn function, a virtual one too: 40, then status 139. B::f throws, but no call runs it.
extern "C" int printf(const char *, ...);
void p(int x) { printf("%d\n", x); }
struct B { [[noreturn]] virtual void f(); virtual ~B() {} }; void B::f() { throw 1; } struct C : B { void f() override { p(40); } }; void u(B &b) { b.f(); p(43); }
int main() { C c; u(c); }
