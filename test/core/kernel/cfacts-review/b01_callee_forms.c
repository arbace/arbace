static int a(const int *p) { return *p; }
static int b(const int *p) { return *p; }
static int c(const int *p) { return *p; }
static int d(const int *p) { return *p; }
static int e(const int *p) { return *p; }
static int h(const int *p) { return *p; }
static int k(const int *p) { return *p; }
static int l(const int *p) { return *p; }
static int (*const tab[])(const int *) = { k };
int main(void) { int x = 1; return (a)(&x) + (*b)(&x) + (&c)(&x) + _Generic(0, int: d, long: e)(&x) + ((int (*)(int *))h)(&x) + tab[0](&x) + (0, l)(&x) - 7; }
