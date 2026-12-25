// cpp-loud-1224: default arguments spread over several declarations of one scope, a member's out of its class too ([dcl.fct.default]/4)
extern "C" int printf(const char *, ...);
int g(int x, int y = 5); int g(int x = 4, int y); int a = g(); int g(int x, int y) { return x * 10 + y; }
int h(int, int, int = 3); int h(int, int = 2, int); int h(int = 1, int, int); int h(int a, int b, int c) { return a * 100 + b * 10 + c; }
struct S { int m(int, int, int = 7); S(int, int = 2); int v; static int s(int, int); }; int k = 6;
int S::m(int a, int b = k, int c) { return a * 100 + b * 10 + c + v; } S::S(int a, int b) : v(a + b) {} int S::s(int a, int b = 4) { return a + b; }
namespace N { int n(int, int = 1); } int N::n(int a = 8, int b) { return a * 10 + b; }
int main() { S s(9); S t(1); printf("%d %d %d %d %d %d %d %d %d %d %d\n", a, g(), g(1), h(), h(4), h(4, 4), s.m(1), t.m(1, 2), S::s(1), N::n(), S(5, 5).v); }
