struct C { int v; C(int x) : v(x) {} C(const C &o) : v(o.v + 1) {} }; struct Q { C c; int n; }; int f() { Q q{C(5), 6}; auto &[x, n] = q; auto m = [=] { return x.v; }; return m(); }
int main() { }
