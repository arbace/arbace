int x = 1; extern int y __attribute__((alias("x")));
static int f(int *d, const int *s) { *d = 5; return *s; }
int main(void) { return f(&x, &y) != 5; }
