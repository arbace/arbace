extern int w __attribute__((weak));
static int f(const int *p) { return p ? *p : 9; }
int main(void) { return f(&w) != 9; }
