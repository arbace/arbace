// cpp-lookup-late-1225: names and argument-dependent lookup see what is declared before the place that asks; refused before
int h(long); int a = h(1); int h(double);
struct S { int v = h(2u, 0); static int h(unsigned, int); }; int g(long); int d(int x = g(1)) { return x; } int g(double); int r = d();
struct D {}; int k(D, long); int f() { return k(D{}, 1); } int k(D, double); int b = f(); int b2 = k(D{}, 1L);
