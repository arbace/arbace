static int f(int n, int *p, int a[(*p)++]) { return n + a[0]; }
int main(void) { int x = 1, b[3] = {5}; int r = f(1, &x, b); return r != 6 || x != 2; }
