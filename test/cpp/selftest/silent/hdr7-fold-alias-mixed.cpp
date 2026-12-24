// cpp-headers-7-1224: an alias template's pack bound to a type and a pack expansion, Pt<T, U...>, its fold neither expanded
// nor kept: refused by name, a limit (a fold over the whole pack or over its elements alone is mangled, hdr7-fold-alias).
extern "C" int printf(const char *, ...);
#define P(n,...) printf("%lld %s\n",(long long)(__VA_ARGS__),n)
template<class... T> using Pt = decltype((T(0) + ...));
template<class T, class... U> Pt<T, U...> f(T x, U... y) { return (x + ... + y); }
int main() { P("mixed", f(2, 0.5) * 2); }
