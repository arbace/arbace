static int f(const int *p);
int main(void) { extern int g; return f(&g) != 19; }
int g = 1;
static int f(const int *p) { int s = *p; g = 9; return s * 10 + *p; }
