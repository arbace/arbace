struct Ua { int n; Ua(int a, int = 0) : n(a) {} Ua(const Ua &o, int = 0) : n(o.n + 1) {} }; int byval(Ua a) { return a.n; } int f() { Ua u(1); return byval(u); }
int main() { }
