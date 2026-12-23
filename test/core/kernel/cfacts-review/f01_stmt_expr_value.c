// a statement expression that declares gives its last value with no operation to show it: a pointer there goes on, an object is read
static int f(int *d, const int *s) { *d = 5; return *s; }
static int g(int *d, const int *s) { *d = 5; return *s; }
static int u1(int *p) { int *q = ({ int z = 0; p; }); return *q; }
static int u2(int *p) { return ({ int z = 0; *p; }); }
static void u3(int *p) { *p = 1; (void) p; p; *p; }
static int u4(int *p) { return ({ *p; }) + ({ int k = 1; p[k]; }); }
int main(void) { int o = 1, a[2] = {0}, x = 3, y[2] = {1, 2}, e = 4, h = 0;
  int r = f(&o, ({ int w; &o; })) == 5 && g(a, ({ int w; a; })) == 5;
  u3(&h); return !(r && u1(&x) == 3 && u2(&e) == 4 && u4(y) == 3 && h == 1); }
