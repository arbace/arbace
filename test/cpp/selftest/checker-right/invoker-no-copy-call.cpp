struct N { int v; N(int x) : v(x) {} N(const N &) = delete; }; int f() { auto l = [](N x) { return x.v + 1; }; return l(N(4)); }
int main() { }
