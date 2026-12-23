// cpp-diff-1223: a structured binding's member get called on the initializer's value category
extern "C" int printf(const char *, ...);
namespace std { template <class T> struct tuple_size; template <unsigned long I, class T> struct tuple_element; }
struct T { int c; template <int I> int get() const & { return 1; } template <int I> int get() & { return 2; } template <int I> int get() && { return 3; } };
template <> struct std::tuple_size<T> { static constexpr int value = 1; }; template <> struct std::tuple_element<0, T> { using type = int; };
int main() { T s{1}; auto &&[a] = T{1}; auto [b] = T{1}; auto &[c] = s; const auto &[d] = s; auto &&[e] = s; printf("%d %d %d %d %d\n", a, b, c, d, e); }
