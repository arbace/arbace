// cpp-adl-off-1225: [basic.lookup.argdep]/1, /3, no argument-dependent lookup: a block's own declaration of the function
extern "C" int printf(const char *, ...);
namespace N { struct S {}; int f(S) { return 1; } }
int f(...) { return 2; } template <class U> int t(U u) { int f(...); return f(u); }
int g(N::S s) { return f(s); }
int main() { N::S s; int f(...); printf("%d %d %d %d\n", f(s), (f)(s), t(s), g(s)); { using N::f; printf("%d\n", f(s)); } }
