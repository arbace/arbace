// cpp-lookup-late-1225: names and argument-dependent lookup see what is declared before the place that asks; refused before
struct D {}; int k(D, long); int a = k(D{}, 1); int k(D, double);
