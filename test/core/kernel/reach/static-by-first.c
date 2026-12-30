/* keep: static int g(int) */
static int g(int);
int g(int x) { return x + 1; }
int f(int x) { return g(x); }
