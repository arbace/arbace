static int f(const int *p) { return p ? *p : 9; }
static int g(const int *p) { return p ? p[0] : 9; }
extern int wa[4] __attribute__((weak));
int main(void) { extern int w; extern int w __attribute__((weak)); return f(&w) != 9 || g(wa) != 9; }
