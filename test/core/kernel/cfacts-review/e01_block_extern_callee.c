int g = 1;
static int f(const int *p) { int s = *p; { extern int g; g = 9; } return s * 10 + *p; }
int main(void) { return f(&g) != 19; }
