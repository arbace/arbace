static int f(const int *p) { return p[(signed char)255]; }
static int g(const int *p) { signed char i = 255; int s = p[i]; i++; return s * 10 + p[i]; }
int main(void) { int a[3] = {1,2,3}; return f(a + 1) != 1 || g(a + 1) != 12; }
