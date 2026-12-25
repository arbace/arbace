struct N { int v; N(int x) : v(x) {} N(const N &) = delete; }; int (*g)(N) = [](N x) { return x.v; };
int main() { }
