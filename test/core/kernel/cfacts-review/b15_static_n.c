static int f(int n, const int p[static 3], const int q[restrict static n]) { return p[2] + q[n - 1]; }
int main(void) { int a[4] = {1,2,3,4}; return f(4, a, a) != 7; }
