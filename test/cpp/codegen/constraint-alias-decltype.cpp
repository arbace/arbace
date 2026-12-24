// cpp-requires-1224: a call in a requirement of a function template whose constraint names an alias of a decltype, `Same<ref_t<T>, ...>`: false
// for every T before, the alias resolved with T unbound for the function's mangled name alone. std::permutable<int *> is one.
extern "C" int printf(const char *, ...);
template <class T> T &&dv() noexcept; template <class T> using ref_t = decltype(*dv<T &>());
template <class T> concept Rd = requires(T t) { *t; }; template <class A, class B> concept Same = __is_same(A, B);
struct Fn { template <class T> requires Rd<T> && Same<ref_t<T>, ref_t<T>> constexpr void operator()(T, T) const {} }; inline constexpr Fn swp;
struct Gn { template <class T> requires Same<ref_t<T>, ref_t<T>> constexpr int operator()(T) const { return 1; } }; inline constexpr Gn g2;
template <class T> concept Sw = Rd<T> && requires(const T a, const T b) { swp(a, a); swp(b, a); };
template <class T> concept All = Sw<T>; template <class T> concept G = requires(T t) { g2(t); };
int main() { printf("%d%d%d ", All<int *>, All<char *>, All<int>); printf("%d%d%d\n", G<int *>, G<int>, G<int **>); }
