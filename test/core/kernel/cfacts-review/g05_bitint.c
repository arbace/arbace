static int f(const int *p) { return p[(_BitInt(3))7]; }
static int g(const int *p) { _BitInt(3) i = 7; return p[i]; }
enum e : signed char { A = -1 };
static int h(const int *p) { enum e i = A; return p[i]; }
static int k(const int *p) { const int i = -1; return p[i]; }
int main(void) { int a[3] = {1,2,3}; return f(a + 1) != 1 || g(a + 1) != 1 || h(a + 1) != 1 || k(a + 1) != 1; }
