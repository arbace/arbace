// cpp-headers-7-1224: a binary right fold, (t - ... - 1), Itanium 5.1.6's fR <operator> <pack> <init>: g++ 15.2's and clang++
// 23's names (NAME.names) and output, alike (main's runs, 2026-12-24). Before, refused, "a dependent decltype's a CXXFoldExpr".
extern "C" int printf(const char *, ...);
#define P(n,...) printf("%lld %s\n",(long long)(__VA_ARGS__),n)
template<class... T> auto f(T... t) -> decltype((t - ... - 1)) { return (t - ... - 1); }
int main() { P("binary right", f(10, 4, 3)); }
