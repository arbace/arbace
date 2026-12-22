// std: gnu++20
// text: {:explicit 1}
struct E { int n; explicit(false) E(int x) : n(x) {} };
int f(E) { return 0; } int f(...) { return 1; }
int main() { return f(3); }
