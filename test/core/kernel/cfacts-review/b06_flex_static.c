struct t { int n; int d[]; };
static struct t v = {3, {1, 2, 3}};
struct o { int n; int d[1]; };
static union { struct o o; int raw[8]; } u = { .raw = {3, 1, 2, 3} };
static int f(const int *p, int n) { int s = 0; for (int i = 0; i < n; i++) s = s * 10 + p[i]; return s; }
static int g(const int *p, int n) { int s = 0; for (int i = 0; i < n; i++) s = s * 10 + p[i]; return s; }
int main(void) { return f(v.d, v.n) != 123 || g(u.o.d, u.o.n) != 123; }
