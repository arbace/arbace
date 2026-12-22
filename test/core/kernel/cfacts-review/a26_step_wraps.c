static int f(const int *p) { int i = 1; i += 4294967294u; int s = p[i]; return s; }
int main(void) { int a[3] = {1,2,3}; return f(a + 1) != 1; }
