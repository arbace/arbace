struct K { int m(int) { return 1; } int m(char *) { return 2; } static int m(long) { return 4; } }; int g(K k, int (K::*p)(double)) { return (k.*p)(1); }
int main() { K k; return g(k, &K::m); } // error: no matching function for call
