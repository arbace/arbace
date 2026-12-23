static int f(const int *p, int n) { return n > 2 ? p[2] : p[0]; }
int main(void) { int x = 4; return f(&x, 1) != 4; }
