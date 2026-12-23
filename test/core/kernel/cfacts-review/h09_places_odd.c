static int f(int *d, const int *s) { *d = 5; return *s; }
typedef int v4 __attribute__((vector_size(16)));
struct bf { int a : 4; int b; };
static int t1(void) { int x = 1; return f(&*&x, &(&x)[0]); }
static int t2(void) { int x[2] = {1, 1}; return f(&0[x], x); }
static int t3(void) { _Complex int z = 1; return f(&__real__ z, (int *)&z); }
static int t4(void) { v4 v = {1, 2}; return f(&((int *)&v)[0], (int *)&v); }
static int t5(void) { int x = 1; { int x = 2; f(&x, &x); } return f(&x, &x); }
static int t6(void) { int x = 1, *p = &x; return f(&x, p); }
static int t7(void) { static int x = 1; int r = f(&x, &x); return r; }
static int t8(void) { int a[3] = {1, 1, 1}, i = 1; return f(&a[i], &a[2 - 1]); }
int main(void) { return t1() != 5 || t2() != 5 || t3() != 5 || t4() != 5 || t5() != 5 || t6() != 5 || t7() != 5 || t8() != 5; }
