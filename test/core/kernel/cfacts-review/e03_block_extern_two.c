static int f(int *d, const int *s) { *d = 5; return *s; }
int main(void) { extern int g; int *z; { extern int g; return f(&g, ({ extern int g; &g; })) != 5; } }
int g = 1;
