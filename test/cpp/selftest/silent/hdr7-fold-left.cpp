// cpp-headers-7-1224: a unary left fold, (... - t), Itanium 5.1.6's fl <operator> <expression>: g++ 15.2's and clang++
// 23's names (NAME.names) and output, alike (main's runs, 2026-12-24). Before, refused, "a dependent decltype's a CXXFoldExpr".
extern "C" int printf(const char *, ...);
#define P(n,...) printf("%lld %s\n",(long long)(__VA_ARGS__),n)
template<class... T> auto f(T... t) -> decltype((... - t)) { return (... - t); }
int main() { P("left", f(10, 2L, 3)); }
