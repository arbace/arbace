// std: gnu++20
// queue 872: a specifier from a macro that is not the first
#define EXPLICIT explicit
struct V { int n; V(double) : n(0) {} inline EXPLICIT V(int) : n(1) {} };
int f(V v) { return v.n; }
int main() { return f(1); }
