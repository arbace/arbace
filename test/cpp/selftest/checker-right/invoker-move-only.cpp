struct M { int v; M(int x) : v(x) {} M(M &&o) : v(o.v) {} }; int f() { auto l = [](M x) { return x.v + 1; }; return l(M(4)); }
int main() { }
