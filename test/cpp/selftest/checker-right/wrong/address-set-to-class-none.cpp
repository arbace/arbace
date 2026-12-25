int h(int a) { return a; } int h(long a) { return a; } struct H { int (*p)(char); H(int (*q)(char)) : p(q) {} }; int call(H x) { return x.p(4); }
int main() { return call(h); } // error: no matching function for call
