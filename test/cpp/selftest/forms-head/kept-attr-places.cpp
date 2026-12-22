// std: gnu++20
// queue 872: the standard attributes before a kept declaration, after a template header, a linkage, in a class
// text: {:type 1, :designator 7}
[[gnu::aligned(64)]] extern int c;
struct E { int n; };
template <class T> struct A { friend bool operator==(const A &, const A &) { return true; } };
[[gnu::noreturn]] void (*nr())();
struct B { [[no_unique_address]] E e = {.n{0}}; [[gnu::packed]] E k[2] = {{.n{0}}, {}}; };
enum { X };
alignas(64) E d[2] = {{.n{0}}, {}};
alignas(64) static E e[2] = {{.n{0}}, {}};
template <class T> [[gnu::aligned(64)]] E f[2] = {{.n{0}}, {}};
extern "C" [[gnu::aligned(64)]] E g[2] = {{.n{0}}, {}};
namespace { [[gnu::aligned(64)]] E h[2] = {{.n{0}}, {}}; }
int main() { return alignof(d) - 64 + alignof(e) - 64 + alignof(f<int>) - 64 + alignof(h) - 64 + alignof(g) - 64; }
