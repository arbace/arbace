static int f(const int *p) { int s = 0; for (int i = 1; i >= 0u; i--) { if (i < -2) break; s = s * 10 + p[i]; } return s; }
int main(void) { int a[6] = {1,2,3,4,5,6}; return f(a + 2) != 4321; }
