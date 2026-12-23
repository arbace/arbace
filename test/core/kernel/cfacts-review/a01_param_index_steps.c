static int f(const int *p, int i) { int s = p[i]; i++; s = s * 10 + p[i]; return s; }
int main(void) { int a[6] = {1,2,3,4,5,6}; return f(a + 3, -3) != 12; }
