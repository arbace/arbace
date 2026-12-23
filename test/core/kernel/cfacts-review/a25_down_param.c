static int f(const int *p, int i) { int s = 0; while (i < 0) { s = s * 10 + p[i]; i += 1; } return s; }
int main(void) { int a[4] = {1,2,3,4}; return f(a + 3, -3) != 123; }
