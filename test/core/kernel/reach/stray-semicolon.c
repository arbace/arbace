/* keep: return x + 1 */
static int never(void) { return 0; };
static int g(int x) { return x + 1; };
int f(int x) { return g(x); };
