int h(int a) { return a; } struct H { int (*p)(long); H(int (*q)(long)) : p(q) {} }; int call(H x) { return x.p(4); }
int main() { return call(h); } // error: no matching function for call
