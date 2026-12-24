struct N { int v; N(int i) : v(i) { } N(const N &) = delete; }; int main() { int (*g)(N) = [](N x) { return x.v; }; N n(1); return g(n); }
// error: call to a deleted function N
