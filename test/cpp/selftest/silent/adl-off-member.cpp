// cpp-adl-off-1225: [basic.lookup.argdep]/1, /3, no argument-dependent lookup: where the ordinary lookup finds a class's member (static, a template, a base's, in a lambda), and a template's name in parentheses
extern "C" int printf(const char *, ...);
namespace N { struct S {}; int f(S) { return 1; } int g(S) { return 1; } template <class T> int h(T) { return 1; } template <class T> int k(T, int = 0) { return 1; } }
template <class T> int h(const T &, long = 0) { return 2; } int k(...) { return 2; }
struct K { static int f(...) { return 2; } template <class T> static int g(const T &, ...) { return 2; } int a(N::S s) { return f(s); } int b(N::S s) { return g(s); } };
struct L : K { int c(N::S s) { return f(s) * 10 + g(s); } };
template <class T> struct Q { static int f(...) { return 2; } int a(T s) { return f(s); } int l(T s) { return [&] { return f(s); }(); } };
int main() { N::S s; printf("%d %d %d %d %d\n", K{}.a(s), K{}.b(s), L{}.c(s), Q<N::S>{}.a(s), Q<N::S>{}.l(s)); int k(...); printf("%d %d %d %d\n", (h)(s), (k)(s), k(s), ((k))(s)); }
