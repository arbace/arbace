static int f(int *p) { *p = 4; return 7; }
int main(void) { int x; x = f(&x); int a[2] = {0}; a[0] = f(&a[0]) + a[0] * 0; return x != 7; }
