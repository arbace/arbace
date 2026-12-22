// std: gnu++20
// queue 872: an empty list with an inherited constructor is empty
struct Arg { int v = 5; };
struct foo { int n; constexpr foo () : n (1) { } constexpr foo (Arg a) : n (a.v) { } };
struct bar : foo { using foo::foo; };
constexpr bar a {};
bar g () { return bar {}; }
int main () { bar b {}; bar *p = new bar {}; return (a.n != 1) + 2 * (b.n != 1) + 4 * (g ().n != 1) + 8 * (p->n != 1); }
