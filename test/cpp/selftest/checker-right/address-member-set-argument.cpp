// &K::m of several members given to a parameter of pointer to member or pointer to function type ([over.over]/1, an exact match)
struct K { int v; int m(int x) { return v + x; } int m(char *) { return 2; } int m(int) const { return 3; } static int m(long) { return 4; } };
int g(K k, int (K::*p)(int)) { return (k.*p)(1); } int o(int (K::*)(char *)) { return 5; } int o(int (*)(int)) { return 6; }
int main() { K k{10}; return g(k, &K::m) + o(&K::m); }
