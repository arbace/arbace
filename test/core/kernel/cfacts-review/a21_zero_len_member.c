struct z { int n; int d[0]; };
static union { struct z z; int raw[8]; } u = { .raw = {3, 1, 2, 3} };
static int f(const int *p, int n) { int s = 0; for (int i = 0; i < n; i++) s = s * 10 + p[i]; return s; }
int main(void) { return f(u.z.d, u.z.n) != 123; }
