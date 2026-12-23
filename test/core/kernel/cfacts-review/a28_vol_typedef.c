typedef volatile int vi; typedef _Atomic int ai;
static int f(vi *p) { return *p; }
static int g(ai *p) { return *p; }
struct vs { int a; volatile int b; };
static int h(struct vs *p) { return p->b; }
static int k(struct vs *p) { struct vs t = *p; return t.b; }
int main(void) { vi a = 1; ai b = 2; struct vs c = {1, 2}; return f(&a) + g(&b) + h(&c) + k(&c) != 7; }
