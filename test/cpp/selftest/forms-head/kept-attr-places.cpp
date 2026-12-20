// std: gnu++20
// queue 872: the standard attributes before a kept declaration, after a template header, a linkage, in a class
// text: {:type 1, :designator 7}
[[gnu::aligned(64)]] extern int c;
struct E { int n; };
template <class T> struct A { friend bool operator==(const A &, const A &) { return true; } };
[[gnu::noreturn]] void (*nr())();
struct B { [[no_unique_address]] E e = {.n{0}}; [[gnu::packed]] int k[2] = {[1] = 0, [0] = 0}; };
enum { X };
alignas(64) int d[2] = {[1] = 0, [0] = 0};
static alignas(64) int e[2] = {[1] = 0, [0] = 0};
template <class T> [[gnu::aligned(64)]] int f[2] = {[1] = 0, [0] = 0};
extern "C" [[gnu::aligned(64)]] int g[2] = {[1] = 0, [0] = 0};
namespace { [[gnu::aligned(64)]] int h[2] = {[1] = 0, [0] = 0}; }
int main() { return alignof(d) - 64 + alignof(e) - 64 + alignof(f<int>) - 64 + alignof(h) - 64 + alignof(g) - 64; }
