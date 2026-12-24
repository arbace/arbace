// cpp-headers-7-1224, a control: an alias template's dependent decltype with no fold, the alias's parameters replaced by
// the function template's, and a function parameter pack's expansion in a decltype, cl 1s sp fp_ (before, the type the
// pattern's analysis gave, an expression's mangled where its type was): g++ 15.2's and clang++ 23's names (NAME.names)
// and output, alike (main's runs, 2026-12-24).
extern "C" int printf(const char *, ...);
#define P(n,...) printf("%lld %s\n",(long long)(__VA_ARGS__),n)
template<class T> using D = decltype(T() + 1);
template<class T, class U> using E = decltype(T() * U());
template<class T> D<T> g(T x) { return x + 1; }
template<class T, class U> E<U, T> k(T x, U y) { return x * y; }
int s() { return 0; } template<class T, class... U> long s(T t, U... u) { return t + s(u...); }
template<class... T> auto m(T... t) -> decltype(s(t...)) { return s(t...); }
int main() { P("alias", g(2L) * sizeof(g(2L))); P("two", k(3, 2L) * sizeof(k(3, 2L))); P("expansion", m(1, 2, 3)); }
