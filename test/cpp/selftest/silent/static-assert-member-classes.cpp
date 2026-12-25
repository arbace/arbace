// cpp-static-assert-1224: the static_asserts of a specialization's member classes and of the local classes of a function template's and of a generic closure's
template <class T> concept Complete = requires { sizeof(T); }; extern "C" int printf(const char *, ...);
template <class T> auto f(T t) { struct L { static_assert(sizeof(T) == 4 && !Complete<L>); T u; struct K { static_assert(sizeof(T) == 4); T w; } k; }; return L{t, {t}}; }
auto g = [](auto x) { struct L { static_assert(sizeof(x) == 4); int u; }; return L{x}.u; };
template <class T> decltype(f(T())) h(T t) { return f(t); } template <class T> auto w(T t) -> decltype(f(t).u) { return f(t).k.w; }
template <class T> struct S8 { template <class U> struct N { static_assert(sizeof(T) == 8 || sizeof(U) == 8); U u; }; struct K { static_assert(sizeof(T) == 4 && !Complete<K>); T u; }; };
int main() { S8<int>::N<long> n{5}; S8<int>::K k{6}; printf("%d %d %d %d %d %d\n", f(1).u, g(2), h(3).k.w, w(4), (int)n.u, k.u); }
