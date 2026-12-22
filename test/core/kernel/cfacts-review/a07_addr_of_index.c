static int f(const int *p) { int s = 0, i = 2, *q = &i; while (i >= 0) { *q = *q - 3; s = s * 10 + p[i]; } return s; }
int main(void) { int a[3] = {1,2,3}; return f(a + 1) != 1; }
