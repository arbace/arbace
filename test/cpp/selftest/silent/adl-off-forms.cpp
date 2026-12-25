// cpp-adl-off-1225: [basic.lookup.argdep]/1, /3, no argument-dependent lookup: a qualified name, one a using-declaration brought, * and & of a function, a template-id, each in parentheses
extern "C" int printf(const char *, ...);
namespace N { struct S {}; int f(S) { return 1; } template <class T> int t(S) { return 1; } }
namespace M { int f(...) { return 2; } template <class T> int t(...) { return 2; } }
using M::f; using M::t;
int main() { N::S s; printf("%d %d %d %d %d %d %d %d %d\n", (N::f)(s), (M::f)(s), M::f(s), (f)(s), f(s), (*f)(s), (&f)(s), (t<int>)(s), t<int>(s)); }
