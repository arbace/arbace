int h(int a) { return a; } int h(long a) { return a; } struct H { H(int (*)(int)) {} }; struct G { G(int (*)(long)) {} }; int call(H) { return 1; } int call(G) { return 2; }
int main() { return call(h); } // error: call is ambiguous
