/* keep: a + b */
static int kd(a, b) int a; int b; { return a + b; }
int f(int x) { return kd(x, 1); }
