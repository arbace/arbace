// std: gnu++20
// queue 872: a designator of an anonymous struct's only member: no braces of the tree's
// text: {:designator 4}
namespace std { typedef decltype(sizeof 0) size_t; template<class T> struct initializer_list { const T *b; size_t n; constexpr size_t size() const { return n; } }; }
struct L { int n; L(int) : n(1) {} L(std::initializer_list<int>) : n(2) {} };
union U1 { struct { L a; }; };
union U2 { struct { int a, b; }; int c; };
struct S1 { union { struct { L a; }; int c; }; };
template<class T> int f(int x, T) { U1 s{.a = x}; return s.a.n; }
template<class T> int g(int x, T) { U2 s{.a = x, .b = 3}; return s.b; }
template<class T> int h(int x, T) { S1 s{.a = x}; return s.a.n; }
int p(int x) { U1 s{.a = x}; return s.a.n; }
int q(int x) { U2 s{.a = x, .b = 3}; return s.b; }
int r(int x) { S1 s{.a = x}; return s.a.n; }
int main() { return (f(5, 0) != 1) + 2 * (g(5, 0) != 3) + 4 * (h(5, 0) != 1) + 8 * (p(5) != 1) + 16 * (q(5) != 3) + 32 * (r(5) != 1); }
