static int f1(const int *p) { return p ? *p : 9; }
static int f2(const int *p) { return p ? *p : 9; }
static int f3(const int *p) { return p ? *p : 9; }
static int f4(const int *p) { return p ? *p : 9; }
static int g(const int *q) { return f1(q) + f2(&q[0]) + f3(&*q) + f4(q + 0); }
int main(void) { return g(0) != 36; }
