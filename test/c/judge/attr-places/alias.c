void *__attribute__((weak)) f(void); int *__attribute__((weak)) x;
static int v = 3; int *__attribute__((alias("y"))) z(void); int *y(void) { return &v; }
int main(void) { return *z() != 3 || __alignof__(x) != 8; }
