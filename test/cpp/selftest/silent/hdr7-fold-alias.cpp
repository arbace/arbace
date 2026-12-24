// cpp-headers-7-1224: an alias template whose decltype folds over its own pack, named in a function template's signature: of
// Pt<T, U> the fold expanded ([temp.variadic]/11), pl E1 E2 and plpl I E1 E2, of Pt<T...> kept, fr; its casts' type typename
// Pr<T>::t, N...E: g++ 15.2's and clang++ 23's names (NAME.names) and output, alike (main's runs, 2026-12-24). Before,
// refused, "a dependent decltype's a CXXFoldExpr".
extern "C" int printf(const char *, ...);
#define P(n,...) printf("%lld %s\n",(long long)(__VA_ARGS__),n)
template<class T> struct Pr { using t = double; }; template<> struct Pr<float> { using t = float; };
template<class... T> using Pt = decltype((typename Pr<T>::t(0) + ...));
template<class... T> using Pb = decltype((0 + ... + typename Pr<T>::t(0)));
template<class T, class U> Pt<T, U> f(T x, U y) { return x + y; }
template<class T, class U> Pb<T, U> g(T x, U y) { return x - y; }
template<class... T> Pt<T...> h(T... x) { return (x + ...); }
int main() { P("double", f(2, 0.5) * 2); P("size", sizeof(f(1.0f, 2.0f)) * 10 + sizeof(f(1, 2.0f))); P("binary", g(3.0f, 1.0f) * sizeof(g(1.0f, 1.0f))); P("pack", h(1.0f, 2.0f, 3.0f) * sizeof(h(1.0f))); }
