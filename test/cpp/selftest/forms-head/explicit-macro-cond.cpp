// std: gnu++20
// queue 872: explicit's condition in a macro
// text: {:explicit 1}
#define NOT_EXPLICIT (false)
struct V { int n; explicit NOT_EXPLICIT V(int) : n(0) {} V(double) : n(1) {} };
int f(V v) { return v.n; }
int main() { return f(1); }
