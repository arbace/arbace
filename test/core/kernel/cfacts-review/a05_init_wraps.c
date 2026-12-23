static int f(const int *p) { int i = 4294967295u; int s = p[i]; i++; return s * 10 + p[i]; }
int main(void) { int a[3] = {1,2,3}; return f(a + 1) != 12; }
