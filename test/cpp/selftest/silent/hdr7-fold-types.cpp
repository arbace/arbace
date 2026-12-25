// cpp-headers-7-1224: a unary right fold of a type parameter pack's constructions, (T(1) * ...), no function parameter: g++
// 15.2's and clang++ 23's names (NAME.names) and output, alike (main's runs, 2026-12-24). Before, refused, "a dependent
// decltype's a CXXFoldExpr".
extern "C" int printf(const char *, ...);
#define P(n,...) printf("%lld %s\n",(long long)(__VA_ARGS__),n)
template<class... T> auto f() -> decltype((T(1) * ...)) { return (T(1) * ...); }
int main() { P("types", f<int, long, short>()); P("size", sizeof(f<int, long>())); }
