// cpp-headers-7-1224: a fold in a decltype in a parameter's type, the parameter named there fL0p_ (Itanium 5.1.6, one
// level out), and in a template argument's: g++ 15.2's and clang++ 23's names (NAME.names) and output, alike (main's runs,
// 2026-12-24). Before, refused, "a dependent decltype's a CXXFoldExpr".
extern "C" int printf(const char *, ...);
#define P(n,...) printf("%lld %s\n",(long long)(__VA_ARGS__),n)
template<int N> struct I { static constexpr int v = N; };
template<class... T> int f(T... t, decltype((t + ...)) *p = nullptr) { return sizeof(*p); }
template<class... T> I<sizeof(decltype((T() + ...)))> g(T...) { return {}; }
int main() { P("param", f<int, long>(1, 2)); P("targ", decltype(g(1, 2L))::v); }
