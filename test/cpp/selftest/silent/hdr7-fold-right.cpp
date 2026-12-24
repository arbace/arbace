// cpp-headers-7-1224: a unary right fold of a function parameter pack in a trailing return type's decltype, Itanium 5.1.6's
// fr <operator> <expression>, the parameter fp_: g++ 15.2's and clang++ 23's names (NAME.names) and output, alike (main's
// runs, 2026-12-24). Before, refused, "a dependent decltype's a CXXFoldExpr".
extern "C" int printf(const char *, ...);
#define P(n,...) printf("%lld %s\n",(long long)(__VA_ARGS__),n)
template<class... T> auto f(T... t) -> decltype((t + ...)) { return (t + ...); }
int main() { P("right", f(1, 2L, 3)); P("size", sizeof(f(1, 2L))); }
