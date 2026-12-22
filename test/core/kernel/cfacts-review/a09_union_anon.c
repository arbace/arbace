struct s { int t; union { int a; int b; }; union { struct { int c, d; }; struct { int e, f; }; }; };
static int f(int *d, const int *s) { *d = 5; return *s; }
static int g(int *d, const int *s) { *d = 6; return *s; }
int main(void) { struct s v = {0}; return f(&v.a, &v.b) != 5 || g(&v.c, &v.e) != 6; }
