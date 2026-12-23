static int f(const int *p, int j) { int s = 0; for (int i = 0; i >= j; i--) s = s * 10 + p[i]; for (int k = 0; k < 1; k++) j++; return s + j * 0; }
int main(void) { int a[3] = {1,2,3}; return f(a + 1, -1) != 21; }
