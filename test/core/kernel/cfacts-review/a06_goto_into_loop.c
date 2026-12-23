static int f(const int *p, int i, int n) { int s = 0; int k = i; goto in; for (; k >= 0; k--) { in: s = s * 10 + p[k]; } return s; }
int main(void) { int a[3] = {1,2,3}; return f(a + 1, -1, 0) != 1; }
