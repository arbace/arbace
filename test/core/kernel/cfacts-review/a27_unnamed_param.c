static int f(int, const int *p) { return *p; }
static int g(const int *p, int) { return *p; }
int main(void) { int a = 4; return f(1, &a) + g(&a, 1) != 8; }
