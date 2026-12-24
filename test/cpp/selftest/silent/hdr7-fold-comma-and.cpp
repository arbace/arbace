// cpp-headers-7-1224: a comma fold and a && fold, each in a decltype of a return type, Itanium 5.1.6's fr cm and fr aa:
// g++ 15.2's and clang++ 23's names (NAME.names) of main's run of this program with the comma fold's result printed, alike
// (main's runs, 2026-12-24); that result, a reference to a parameter of a call that has returned, is no longer read (g++'s
// run faulted there, clang's printed 7), the && fold's output clang's. Before, refused, "a dependent decltype's
// a CXXFoldExpr".
extern "C" int printf(const char *, ...);
#define P(n,...) printf("%lld %s\n",(long long)(__VA_ARGS__),n)
template<class... T> auto f(T... t) -> decltype((t , ...)) { return (t , ...); }
template<class... T> auto g(T... t) -> decltype((t && ...)) { return (t && ...); }
int main() { (void)f(1, 2, 7L); P("and", g(1, true, 2L)); }
