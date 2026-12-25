// cpp-adl-off-1225: [basic.lookup.argdep]/1, /3, no argument-dependent lookup: a name in parentheses, in a template too
extern "C" int printf(const char *, ...);
namespace N { struct S {}; int f(S) { return 1; } struct T { friend int h(T) { return 1; } }; }
int f(...) { return 2; } template <class U> int t(U u) { return (f)(u) * 10 + f(u); } int h(...) { return 2; }
int main() { N::S s; N::T x; printf("%d %d %d %d %d\n", (f)(s), f(s), t(s), (h)(x), h(x)); }
