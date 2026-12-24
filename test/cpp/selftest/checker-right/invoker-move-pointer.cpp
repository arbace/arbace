struct N { int v; N(int i) : v(i) { } N(N &&) = default; }; int main() { int (*g)(N) = [](N x) { return x.v; }; return g(N(0)); }
